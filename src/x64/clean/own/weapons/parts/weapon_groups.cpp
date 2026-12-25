// weapon_groups.cpp - the player's choice of weapons on a ship, bomber or boat: group 1 to 7 of the guns of his unit (and of the boats of a formation), and the screens that show them.
// What a group is (keys, roles, sights, which guns) is the table of weapon_groups.h; this file puts its functions in the game's places.
#include "own/shared/mission_end.h"
#include "../../shared/owners.h"
#include "../racks/racks_types.h"
#include "own/shared/stock.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/strings.h"
#include "weapon_groups.h"
#include "target_pick.h"
#include "../shell_kinds.h"
#include "../director/state/settings.h"
#include "../scale_fire.h"
#include "../../shared/player_text.h"
#include <cstdio>
#include <cstring>

namespace weapons::groups {
using namespace weapons::racks;
namespace hud {
}  // namespace hud
namespace {
// the game's memory and calls for the functions of weapon_groups.h
struct GameMemory {
    struct Result { u32 eax; };
    static u8 r8(u32 a) { return *reinterpret_cast<const u8*>(static_cast<uintptr_t>(a)); }
    static u32 r32(u32 a) { return *reinterpret_cast<const u32*>(static_cast<uintptr_t>(a)); }
    static float rf(u32 a) { return *reinterpret_cast<const float*>(static_cast<uintptr_t>(a)); }
    static void w32(u32 a, u32 v) { *reinterpret_cast<u32*>(static_cast<uintptr_t>(a)) = v; }
    static void w8(u32 a, u8 v) { *reinterpret_cast<u8*>(static_cast<uintptr_t>(a)) = v; }
    static bool isPlayersChoice(u32 director) { return weapons::director::targetRuleOf(director).isPrimary != 0; }
    static Result call(u32 function, u32 self, const u32* words, int count, int, u32 second = 0) {
        x32::Cpu& c = *x32::cur();
        const u32 stack = c.esp, edx = c.edx;
        c.esp -= 4 + 4 * static_cast<u32>(count);
        x32::m32(c.esp) = 0xC0DE;
        for (int i = 0; i < count; ++i) x32::m32(c.esp + 4 + 4 * static_cast<u32>(i)) = words[i];
        c.ecx = self;
        c.edx = second;
        x32::call(c, function);
        c.esp = stack;
        c.edx = edx;
        return {c.eax};
    }
};
GameMemory memory;
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }
struct UnitWatcher { u32 table, links[3]; u8 isActive, unknown11[3]; Ref<Unit> unit; };
static_assert(sizeof(UnitWatcher) == 0x18);
UnitWatcher* begin(UnitWatcher* watcher, u32 table, Unit* unit) {
    watcher->table = table;
    watcher->links[0] = watcher->links[1] = watcher->links[2] = 0;
    watcher->isActive = 1;
    setRef(watcher->unit, unit);
    if (unit) callRegisters(exe::fn::entity::watch, unit, watcher);
    return watcher;
}
UnitWatcher* beginPlain(UnitWatcher* watcher, Unit* unit) { return begin(watcher, exe::vtable::WeaponGroupWatcher, unit); }
UnitWatcher* beginUnit(UnitWatcher* watcher, Unit* unit) { return begin(watcher, exe::vtable::WeaponGroupUnitWatcher, unit); }
UnitWatcher* copyPlain(UnitWatcher* watcher, const UnitWatcher* from) { return begin(watcher, exe::vtable::WeaponGroupWatcher, from->unit.get()); }
template <u32 TABLE> void end(UnitWatcher* watcher) {
    watcher->table = TABLE;
    if (watcher->unit) callRegisters(exe::fn::entity::watchEnds, watcher->unit.get(), watcher);
    call(exe::fn::observer::end, watcher);
}
void watchUnit(UnitWatcher* watcher, Unit* unit) { watch(reinterpret_cast<Watcher*>(watcher), unit); }

// ---- a list of watched units. Others know the watchers by address, so a growing list must register each one anew
struct UnitList { Ref<UnitWatcher> items; s32 count, capacity; };
void removeItem(UnitWatcher* item) { callVirtual(item, 0, {0}); }
void reserve(UnitList* list, s32 wanted) {
    wanted = std::max(wanted, 1);
    if (list->capacity >= wanted) return;
    auto* larger = static_cast<UnitWatcher*>(game::allocate(static_cast<u32>(wanted) * sizeof(UnitWatcher)));
    for (s32 i = 0; i < list->count; ++i) beginUnit(&larger[i], list->items[i].unit.get());
    for (s32 i = 0; i < list->count; ++i) removeItem(&list->items[i]);
    game::release(list->items.get());
    setRef(list->items, larger);
    list->capacity = wanted;
}
void append(UnitList* list, const UnitWatcher* from) {
    if (list->count == list->capacity) reserve(list, std::max(2 * list->capacity, 1));
    if (UnitWatcher* slot = list->items.get() + list->count; slot != nullptr) beginUnit(slot, from->unit.get());   // 546779: placement new tests the place
    ++list->count;
}
void resize(UnitList* list, s32 wanted) {
    if (wanted > list->capacity) reserve(list, wanted);
    for (s32 i = list->count; i < wanted; ++i)
        if (UnitWatcher* slot = list->items.get() + i; slot != nullptr) beginUnit(slot, nullptr);              // placement new tests the place, as append
    while (wanted < list->count) removeItem(&list->items[--list->count]);
    list->count = wanted;
}

// ---- the screen
struct Screen {
    u8 unknown00[5];
    u8 givesHints, unknown06[2];
    u8 watcherPart[0x14];                                                 // hears events of the units
    u8 isShown, unknown1D[3];
    UnitList units;                                                       // the first one is steered
    UnitWatcher camera;
    s32 group;
    u8 unknown48[0xC];
    u32 unknown54;
    u8 unknown58[0xD4 - 0x58];
    u8 isSuspended, unknownD5, isRocketLesson, unknownD7[0xE4 - 0xD7];
    Ref<Ref<void>> lockMarks;
    s32 lockCount;
    u32 unknownEC;
    Ref<Ref<void>> lockTexts;
    u8 unknownF4[0x100 - 0xF4];
    u8 unknown100;
};
FIELD_AT(Screen, isShown, 0x1C); FIELD_AT(Screen, units, 0x20); FIELD_AT(Screen, camera, 0x2C); FIELD_AT(Screen, group, 0x44); FIELD_AT(Screen, isSuspended, 0xD4); FIELD_AT(Screen, lockMarks, 0xE4);
FIELD_AT(Screen, lockTexts, 0xF0); FIELD_AT(Screen, unknown100, 0x100);
Unit* unitOf(const Screen* s, s32 i) { return s->units.items[i].unit.get(); }
bool hasMine(const Unit* unit, s32 role) { return call<bool>(exe::fn::unit::isLocalPlayersRole, unit, {role}); }
void takeRoles(const Unit* unit, u32 roles, s32 player) { call(exe::fn::message::sendRole, unit, {roles, player}); }
bool anyHasGroup(const Screen* s, s32 group) { return call<bool>(exe::fn::weaponGroups::anyHasGroup, s, {group}); }
// the stations of a unit that a group needs
u32 rolesOf(s32 group) { const weapon_groups::GroupRow* r = weapon_groups::rowOf(group); return r ? r->roleBits : 0; }
bool iServe(const Screen* s, const Unit* unit) { return weapon_groups::holdsOnUnit(memory, addressOf(unit), s->group); }
bool iServeAny(const Screen* s, s32 role) {
    for (s32 i = 0; i < s->units.count; ++i) if (unitOf(s, i) && hasMine(unitOf(s, i), role)) return true;
    return false;
}
bool holdsGroup(const Screen* s) { return weapon_groups::holdsOnScreen(memory, addressOf(s)); }
void select(Screen* s, s32 group) { weapon_groups::selectGroup(memory, addressOf(s), group); }
void step(Screen* s, u32 forwards, u32) {                                 // to the next group that one of the units has
    if (s->units.count <= 0 || !unitOf(s, 0)) return;                     // the game reads the first unit of an empty list
    weapon_groups::stepGroup(memory, addressOf(s), forwards);
}
bool hasGroup(const Unit* unit, s32 group) { return weapon_groups::hasGroup(memory, addressOf(unit), static_cast<u32>(group)); }
void setUnitRoles(const Screen* s, const Unit* unit, u32 on) { weapon_groups::setUnitGroupRoles(memory, addressOf(s), addressOf(unit), on); }
void updateSight(const Screen* s) { weapon_groups::updateSight(memory, addressOf(s)); }

// ---- the missile groups in the game's own functions (thiscall; stock_00... = the game's own part, own/shared/stock.h)
constexpr u32 kAcceptsGun = game::exe::fn::unit::gunAimAcceptsDevice, kApplyAim = game::exe::fn::unit::applyGunAim, kUpdateScreen = game::exe::fn::weaponGroups::update;
// 00954210 Unit_GunAimMessageAcceptsDevice(type, gun), ret 8: a missile launcher answers no stock group (it is in group 6 / 7)
void acceptsGun(x32::Cpu& c) {
    if (const u32 gun = x32::m32(c.esp + 8))
        if (const int answer = weapon_groups::missileAccepts(memory, gun); answer >= 0) {
            c.eax = (c.eax & ~0xFFu) | static_cast<u32>(answer);
            c.esp += 12;
            return;
        }
    stock_00954210(c);
}
// 00959C20 Unit_ApplyGunAimMessage(message), ret 4: group 6 / 7 = one missile per press of fire (weapon_groups.h fireMissile), else the game's
u32 g_heldLogged = 0;
void applyAim(x32::Cpu& c) {
    const u32 stack = c.esp, unit = c.ecx, message = x32::m32(c.esp + 4), group = x32::m32(message + weapon_groups::at::messageGroup);
    if (!weapon_groups::isMissileGroup(group)) {
        weapon_groups::leaveMissileGroups(memory, unit);
        stock_00959C20(c);
        return;
    }
    const u32 edx = c.edx;
    const bool pressed = memory.r8(message + weapon_groups::at::messageFirePressed) != 0;
    weapon_groups::Fired said;
    const u32 gun = weapon_groups::fireMissile(memory, unit, message, group, &said);
    const s32 type = weapon_groups::chosenType(memory, unit, group);
    if (gun) x32::glog("weapon groups: fire group %u type %d launcher %08X target %08X%s", group, type, gun, said.target,
                       pressed ? "" : " (held cell loaded)");
    else if (said.refused != weapons::missile::rule::Refusal::None)
        x32::glog("weapon groups: fire group %u type %d target %08X refused: %s", group, type, said.target, weapons::missile::rule::textOf(said.refused));
    else if (pressed && g_heldLogged < 64) {
        ++g_heldLogged;
        x32::glog("weapon groups: fire group %u type %d: no cell loaded, the press waits %.0f s", group, type, weapons::missile::kPressKept);
    }
    c.ecx = unit;
    c.edx = edx;
    c.esp = stack + 8;
}
// ---- ours ([scale_fire] shells=1, shell_kinds.h): the kinds of shell of the player's ship
const Shot* normalShellOf(Gun& gun) {                                     // the default class of a gun that fires shells, else null
    const Ammunition* ammunition = gun.ammunition.get();
    const Shot* shot = ammunition ? ammunition->shot.get() : nullptr;
    return shot && shot->kind >= 4 && shot->kind <= 7 ? shot : nullptr;  // 4..7: shells (shots_types.h)
}
template <class F> void forShellGuns(const Unit* unit, F f) {             // f(gun, default class, family) for the guns with more than one kind
    guns::forParts(unit, kGunKind, [&](Gun& gun) {
        shell_kinds::Family family;
        if (const Shot* normal = normalShellOf(gun); normal && shell_kinds::familyOf(normal, &family)) f(gun, normal, family);
    });
}
const Unit* unitAtAddress(u32 unit) { return reinterpret_cast<const Unit*>(static_cast<uintptr_t>(unit)); }
// key B in the artillery group: every gun of the ship that has the next kind unloads and starts a whole reload of it
void cycleShells(u32 lead) {
    const Unit* const unit = unitAtAddress(lead);
    if (!::scale_fire::settings().shells || !unit) return;
    bool available[shell_kinds::kKinds] = {};
    shell_kinds::Kind now = shell_kinds::chosenFor(unit);
    forShellGuns(unit, [&](Gun&, const Shot*, const shell_kinds::Family& f) {
        for (int k = shell_kinds::kAP; k < shell_kinds::kKinds; ++k) available[k] |= f.has(static_cast<shell_kinds::Kind>(k));
        if (now == shell_kinds::kDefault) now = f.normal;
    });
    const shell_kinds::Kind next = shell_kinds::nextKind(available, now);
    if (next == shell_kinds::kDefault) return;
    shell_kinds::choose(unit, next);
    int reloading = 0;
    forShellGuns(unit, [&](Gun& gun, const Shot* normal, const shell_kinds::Family& f) {
        const shell_kinds::Kind kind = f.has(next) ? next : f.normal;
        if (shell_kinds::loadedIn(&gun, normal, f.normal) == kind) return;
        shell_kinds::load(&gun, normal, kind);
        for (s32 b = 0; b < gun.barrelCount; ++b) {
            const float left = gun.reloadLeft.get()[b], whole = gun.reloadTime.get()[b];
            constexpr float kNever = 3.40282347e+38f;                     // no ammunition left: stays
            if (!(whole > 0.0f) || left >= kNever) continue;
            call(exe::fn::gun::setReload, &gun, {b, left > whole ? left : whole, 1});
            ++reloading;
        }
    });
    x32::glog("shell kinds: B -> %s, %d barrels reload", shell_kinds::nameOf(next), reloading);
}
// 005484F0 HudWeaponGroupScreen_Update: keys 5 / 6 choose group 6 / 7, the same key again or G the next missile type; then the game's update
void missileKeys(u32 s) {
    using weapon_groups::at::screenUnitCount;
    if (!memory.r32(s + 0x40) || !memory.r32(s + screenUnitCount)) return;   // the first tests of 5484F0
    const u32 lead = weapon_groups::unitAt(memory, s, 0);
    if (!lead || !memory.r32(weapon_groups::calls::player) || !weapon_groups::callAl(memory, weapon_groups::calls::isMine, lead, {0})) return;
    const u32 game = memory.r32(weapon_groups::calls::gameSession);
    const auto pressed = [&](u32 action) { return weapon_groups::callAl(memory, weapon_groups::calls::wasPressed, game, {action}) != 0; };
    if (weapon_groups::isKindOf(memory, lead, weapon_groups::at::kindPlane)) { weapon_groups::planeMissileKeys(lead); return; }   // a bomber: its racks
    const u32 current = memory.r32(s + weapon_groups::at::screenGroup);
    for (const weapon_groups::GroupRow& r : weapon_groups::kGroups)
        if (weapon_groups::isMissileGroup(static_cast<u32>(r.group)) && pressed(r.keyAction)) {
            if (current == static_cast<u32>(r.group)) weapon_groups::cycleType(memory, s, current);
            else weapon_groups::selectGroup(memory, s, static_cast<s32>(r.group));
            x32::glog("weapon groups: key %u -> group %u, type %d", r.keyAction, memory.r32(s + weapon_groups::at::screenGroup),
                      weapon_groups::chosenType(memory, lead, memory.r32(s + weapon_groups::at::screenGroup)));
            return;
        }
    if (current == static_cast<u32>(weapon_groups::WeaponGroup::Artillery) && pressed(weapon_groups::kShellCycleAction)) { cycleShells(lead); return; }
    if (!pressed(weapon_groups::kCycleMissileAction)) return;
    if (weapon_groups::isMissileGroup(current)) {
        weapon_groups::cycleType(memory, s, current);
        x32::glog("weapon groups: G -> group %u, type %d", current, weapon_groups::chosenType(memory, lead, current));
        return;
    }
    // outside the missile groups (23.12): G goes in, to group 6, else 7 - the pad has no keys 5 / 6, its B is this action (Inputs.lua)
    for (const auto group : {weapon_groups::WeaponGroup::AntiShip, weapon_groups::WeaponGroup::Sam})
        if (weapon_groups::screenHasGroup(memory, s, static_cast<s32>(group))) {
            weapon_groups::selectGroup(memory, s, static_cast<s32>(group));
            x32::glog("weapon groups: G -> into group %u, type %d", static_cast<u32>(group), weapon_groups::chosenType(memory, lead, static_cast<u32>(group)));
            return;
        }
}
// key X: the unit under the crosshair becomes the target (target_pick.h; right click still cycles)
void pickKey() {
    const u32 game = memory.r32(weapon_groups::calls::gameSession);
    if (!game || !weapon_groups::callAl(memory, weapon_groups::calls::wasPressed, game, {target_pick::kPickAction})) return;
    target_pick::OrderRecord record{};
    target_pick::Why why{};
    const u32 target = target_pick::pickUnderCrosshair(memory, addressOf(&record), &why);
    x32::glog("target pick: %08X (%s)", target, target_pick::nameOf(why));
    if (!target) weapons::missile::rule::tellPlayer(weapons::missile::rule::Refusal::NothingUnderCrosshair);
}
// while group 6 / 7 is chosen the missiles of the screen's units are the player's (missiles/player_shot.h MissilesSelected). Reads memory only: after
// the game's update, whose registers stay as they are.
void holdMissiles(u32 s) {
    namespace msl = weapons::missile;
    const u32 player = memory.r32(weapon_groups::calls::player);
    const bool chosen = player && memory.r32(s + weapon_groups::at::screenActive) && weapon_groups::isMissileGroup(memory.r32(s + weapon_groups::at::screenGroup));
    const bool was = msl::missilesSelected().player.load() != 0;
    if (chosen) msl::selectMissiles(player, static_cast<int>(memory.r32(s + weapon_groups::at::screenUnitCount)), [&](int i) { return weapon_groups::unitAt(memory, s, i); }, [&](int i) {
        const u32 unit = weapon_groups::unitAt(memory, s, i);
        const s32 type = unit ? weapon_groups::chosenType(memory, unit, memory.r32(s + weapon_groups::at::screenGroup)) : 0;
        return type > 0 ? type : 0;
    });
    else msl::selectNoMissiles();
    if (chosen != was) x32::glog("weapon groups: the missiles are the %s", chosen ? "player's (group chosen)" : "crew's again");
}
void updateScreen(x32::Cpu& c) {
    const u32 ecx = c.ecx, edx = c.edx;
    pickKey();
    missileKeys(ecx);
    c.ecx = ecx;
    c.edx = edx;
    stock_005484F0(c);
    holdMissiles(ecx);
}
void release(Screen* s) {                                                 // the player leaves: the guns are the crew's again
    weapons::missile::selectNoMissiles();
    for (s32 i = 0; i < s->units.count; ++i)
        if (unitOf(s, i)) weapon_groups::leaveMissileGroups(memory, addressOf(unitOf(s, i)));
    for (s32 i = 0; i < s->units.count; ++i)
        if (unitOf(s, i)) guns::forParts(unitOf(s, i), kTurretKind, [](Gun& gun) { at<u8>(&gun, 0x490) = 0; });
    for (s32 i = 0; i < s->units.count; ++i)
        if (unitOf(s, i) && rolesOf(s->group)) takeRoles(unitOf(s, i), rolesOf(s->group), 0);
    call(exe::fn::weaponGroups::leaveView, s);
    s->unknown100 = 0;
    s->isRocketLesson = 0;
}
struct LessonUnit { u8 unknown00[0x64]; };
void bind(Screen* s, Unit* unit, Entity* camera) {
    constexpr s32 kFormationKind = 28, kShipKind = 6, kFirstExcept = 8, kSecondExcept = 14, kFirstOfShips = 3;                     // ?
    watchUnit(&s->camera, static_cast<Unit*>(camera));
    s->unknown54 = 0;
    if (!unit) { resize(&s->units, 0); return; }
    const bool isNew = s->units.count == 0 || unitOf(s, 0) != unit;
    resize(&s->units, 0);
    UnitWatcher first;
    beginUnit(&first, unit);
    append(&s->units, &first);
    end<exe::vtable::WeaponGroupWatcher>(&first);
    if (unit->isKindOf(kFormationKind))
        for (s32 i = 0; i < at<s32>(unit, 0x77C); ++i) {
            const auto* member = reinterpret_cast<const UnitWatcher*>(&at<Ref<LessonUnit>>(unit, 0x778)[i]);
            if (member->unit) append(&s->units, member);
        }
    if (isNew) {
        s->group = 0;
        step(s, 1, 1);
        if (unit->isKindOf(kShipKind) && !unit->isKindOf(kFirstExcept) && !unit->isKindOf(kSecondExcept)) select(s, kFirstOfShips);
    } else if (anyHasGroup(s, s->group)) call(exe::fn::weaponGroups::giveAll, s, {1});
    else step(s, 1, 0);
    call(exe::fn::weaponGroups::hint, s);
    const void* lesson = owners::playerObject<Ref<void>>().get();
    s->isRocketLesson = lesson && std::strcmp(callVirtual<const char*>(lesson, 4), "LST - Rocket") == 0;
}
void rebind(Screen* s) { bind(s, s->units.count ? unitOf(s, 0) : nullptr, s->camera.unit.get()); }
void onEvent(u8* watcherPart, const Unit* unit, s32 event, u32) {         // a unit lost a gun
    constexpr s32 kGunsChanged = 5;
    auto* s = reinterpret_cast<Screen*>(watcherPart - 8);
    if (event != kGunsChanged) return;
    for (s32 i = 0; i < s->units.count; ++i) {
        if (unitOf(s, i) != unit) continue;
        if (!s->group || !anyHasGroup(s, s->group)) step(s, 1, 0);
        return;
    }
}
void turnCamera(const Screen* s, float yaw) { if (s->camera.unit) call(exe::fn::weaponGroups::turnCamera, s->camera.unit, {yaw}); }
void resetCamera(const Screen* s) { turnCamera(s, 0.0f); }
void suspend(Screen* s) { s->isSuspended = 1; s->isShown = 0; }
void resume(Screen* s) {
    s->isSuspended = 0;
    s->isShown = 1;
    for (s32 i = 0; i < s->lockCount; ++i) {
        callVirtual(s->lockMarks[i].get(), 13, {0});
        callVirtual(s->lockTexts[i].get(), 13, {0});
    }
    call(exe::fn::weaponGroups::hideSlots, s);
}
struct FirstUseColour { float rgba[4]; u32 made; };                       // made: bit 0, set by the first use
float* red() {
    auto& colour = global<FirstUseColour>(exe::var::weaponGroups::red);
    if (!(colour.made & 1)) colour = {{1.0f, 0.0f, 0.0f, 1.0f}, colour.made | 1};
    return colour.rgba;
}

// ---- the screen of the man at the bombs
Screen* groupScreen() { return at<Ref<Screen>>(owners::view<Ref<void>>().get(), 0x50).get(); }
void* binoculars() { return at<Ref<void>>(owners::view<Ref<void>>().get(), 0x4C).get(); }
struct BomberScreen {
    u32 table, unknown04;
    UnitWatcher bomber;
    Ref<Unit> shown;
    u32 unknown24;
    Ref<Entity> camera;
    u32 page;
};
FIELD_AT(BomberScreen, camera, 0x28);
bool isWatching(UnitWatcher& watcher) { return callRegisters<bool>(exe::fn::entity::isWatching, watcher.unit.get(), &watcher); }
void startWatching(UnitWatcher& watcher) { if (watcher.unit && !isWatching(watcher)) callRegisters(exe::fn::entity::watch, watcher.unit.get(), &watcher); }
void giveBack(const BomberScreen* s) {                                    // all stations of the plane, and of the bomber that it leads ?
    release(groupScreen());
    Unit* bomber = s->bomber.unit.get();
    if (!bomber) return;
    takeRoles(bomber, 0x1FE, 0);
    if (const Unit* other = at<Ref<Unit>>(bomber, 0x9D4).get()) takeRoles(other, 4, 0);
}
void enterBomber(BomberScreen* s) {
    bind(groupScreen(), s->bomber.unit.get(), s->camera.get());
    startWatching(s->bomber);
}
void leaveBomber(const BomberScreen* s) {
    giveBack(s);
    call(exe::fn::binoculars::reset, binoculars());
}
void bindBomber(BomberScreen* s, Unit* bomber) {
    giveBack(s);
    if (s->bomber.unit && isWatching(s->bomber)) callRegisters(exe::fn::entity::watchEnds, s->bomber.unit.get(), &s->bomber);
    setRef(s->bomber.unit, bomber);
    call(exe::fn::weaponGroups::bomberCamera, s);
    enterBomber(s);
    if (bomber) s->unknown24 = at<u32>(bomber, 0x9F0);
}
void beginBomberScreen(BomberScreen* s) {
    call(exe::fn::weaponGroups::beginScreen, s);
    s->shown.address = s->bomber.unit.address = s->camera.address = 0;
    const game::OwnedString name("GUI_bomber");
    s->page = call(exe::fn::weaponGroups::loadPage, call(exe::fn::gui::managerOf, 0), {&name, 1, 0});
}
void endBomberScreen(BomberScreen* s) {
    s->table = exe::vtable::WeaponGroupBomber;
    s->bomber.table = exe::vtable::WeaponGroupBomberWatcher;
    call(exe::fn::gui::removePage, call(exe::fn::gui::managerOf, 0), {s->page});
    call(exe::fn::observer::end, &s->bomber);
    call(exe::fn::weaponGroups::endScreen, s);
}
void collectPages(BomberScreen* s, void* list) { call(exe::fn::gui::addPage, list, {&s->page}); }

#define ROW(ADDRESS, NAME, ...) {ADDRESS, "weapon_groups", NAME, game::entryOf<x32::CC_THISCALL, &__VA_ARGS__>()}
x32::Rep rows[] = {
    ROW(0x5460A0, "beginPlain", beginPlain), ROW(0x546310, "beginUnit", beginUnit), ROW(0x545F50, "copyPlain", copyPlain), ROW(0x545600, "endUnit", end<exe::vtable::WeaponGroupWatcher>), ROW(0x545550, "endCamera", end<exe::vtable::WeaponGroupCameraWatcher>),
    ROW(0x546370, "reserve", reserve), ROW(0x546730, "append", append), ROW(0x5467B0, "resize", resize),
    ROW(0x545370, "iServe", iServe), ROW(0x545B80, "iServeAny", iServeAny), ROW(0x5484B0, "select", select), ROW(0x548410, "step", step), ROW(0x5470C0, "release", release),
    ROW(0x545E50, "holdsGroup", holdsGroup), ROW(0x9542B0, "hasGroup", hasGroup), ROW(0x545410, "setUnitRoles", setUnitRoles), ROW(0x548300, "updateSight", updateSight),
    {kAcceptsGun, "weapon_groups", "acceptsGun", acceptsGun}, {kApplyAim, "weapon_groups", "applyAim", applyAim}, {kUpdateScreen, "weapon_groups", "missileKeys", updateScreen},
    ROW(0x549260, "bind", bind), ROW(0x549430, "rebind", rebind), ROW(0x549200, "onEvent", onEvent), ROW(0x5452B0, "turnCamera", turnCamera), ROW(0x545270, "resetCamera", resetCamera),
    ROW(0x545360, "suspend", suspend), ROW(0x545AC0, "resume", resume), {0x545750, "weapon_groups", "red", GAME_STDCALL(red)},
    ROW(0x519120, "enterBomber", enterBomber), ROW(0x519160, "leaveBomber", leaveBomber), ROW(0x519B00, "bindBomber", bindBomber), ROW(0x519830, "beginBomberScreen", beginBomberScreen),
    ROW(0x5193D0, "endBomberScreen", endBomberScreen), ROW(0x519D40, "collectPages", collectPages),
};
extern "C" const x32::Fn k3a_00545360 = (game::entryOf<x32::CC_THISCALL, &suspend>()); extern "C" void k3_00545360(x32::Cpu& c) { k3a_00545360(c); }   // K3 direct target
const bool installed = game::install(rows);
// 545410 was auto_ai's (generated_ai/xai536800e_01.cpp, row removed there): a replace.ini that switches auto_ai switches this row too
const bool movedFromAutoAi = (x32::rep_came_from(game::exe::fn::weaponGroups::setUnitGroupRoles, "auto_ai"), true);
}  // namespace
}  // namespace weapons::groups

namespace weapon_groups {
// Prefer the selected load when a secondary battery lacks it.
int loadedShellKind(u32 unit) {
    using namespace shell_kinds;
    if (!unit || !::scale_fire::settings().shells) return kDefault;
    const auto* ship = weapons::groups::unitAtAddress(unit);
    const Kind chosen = chosenFor(ship);
    Kind shown = kDefault;
    weapons::groups::forShellGuns(ship, [&](auto& gun, auto normal, const Family& f) {
        const Kind loaded = loadedIn(&gun, normal, f.normal);
        if (shown == kDefault || loaded == chosen) shown = loaded;
    });
    return shown;
}
bool leavesStockGroups(u32 gun) { return leavesStockGroups(weapons::groups::memory, gun); }
// ---- the player's plane: keys 5 / 6 / G (and the jet's old 3, 1 / 2) choose the type its racks release (weapon_groups.h planePick)
namespace {
constexpr u32 kNarrativeOfGame = 8680;                                      // Game +21E8h: the narrative list (wpn.cpp Legacy32_Game)
struct GuestText { s32 length; u32 text; };                                  // the asm's text argument of NarrativeList_ReplaceAll (wpn.cpp Legacy32_StrRef)
u32 guestAddress(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }   // a static of the program: below 4 GB
using ::text::playerText;
// the line on screen at once, as the asm's SHOW (WPNCYCLE6: "WEAPON SELECTED: <name> (<ammo>)")
void sayOnPlane(const std::string& line) {
    static char text[256];
    static GuestText said, empty;
    strncpy_s(text, line.c_str(), _TRUNCATE);
    said = {static_cast<s32>(std::strlen(text)), guestAddress(text)};
    empty = {0, guestAddress(text + std::strlen(text))};
    x32::glog("plane missiles: %s", ::text::inEnglish(text).c_str());
    const u32 game = weapons::groups::memory.r32(owners::gamePlace());
    const u32 narrative = game ? weapons::groups::memory.r32(game + kNarrativeOfGame) : 0;
    if (!narrative) return;
    const u32 words[] = {guestAddress(&said), guestAddress(&empty), 0};
    weapons::groups::GameMemory::call(game::exe::fn::narrativeList::replaceAll, narrative, words, 3, 0);
}
// the name of a type: its missile's vehicle (the HUD line of the ship groups), else the rack's DeviceClass Name
void nameOf(const PlaneType& t, char* out, size_t size) {
    auto& e = weapons::groups::memory;
    u32 name = t.vehicle ? e.r32(t.vehicle + at::vehicleClassName) : 0;
    if (!name) name = e.r32(t.cls + at::deviceName);
    size_t n = 0;
    for (u32 a = name; a && e.r8(a) && n + 1 < size; ++a) out[n++] = static_cast<char>(e.r8(a));
    if (!n) out[n++] = '?';
    out[n] = 0;
}
}  // namespace
namespace {
u32 lastAction = 0;
float lastTime = -1.0f;
const ::game::mission_end::Registered kPlaneKeyEnd("plane missile keys", nullptr, +[] { lastAction = 0; lastTime = -1.0f; });
}
bool planeMissileKeys(u32 plane) {
    auto& e = weapons::groups::memory;
    const u32 game = e.r32(calls::gameSession);
    if (!plane || !game || e.r8(plane + at::unitIsDead)) return false;
    struct KeyRow { u32 action; PlaneKey key; };
    static constexpr KeyRow kKeys[] = {{kAntiShipAction, PlaneKey::AntiShip}, {kSamAction, PlaneKey::Sam}, {kCycleMissileAction, PlaneKey::Cycle},
                                       {kAamToggleAction, PlaneKey::Sam}, {kAamFireAction, PlaneKey::Leave}};
    const KeyRow* hit = nullptr;
    for (const KeyRow& k : kKeys)
        if (callAl(e, calls::wasPressed, game, {k.action})) { hit = &k; break; }
    if (!hit) return false;
    // the plane's HUD and the bomber's group screen may both ask in one frame: one press, one change
    const float now = e.rf(game::exe::var::gameTime);
    if (hit->action == lastAction && now >= lastTime && now - lastTime < 0.05f) return true;
    lastAction = hit->action;
    lastTime = now;
    using weapons::missile::JetSelection;                                    // the asm's jet selection (missile_kind.h)
    const auto field = [](size_t at) { return game::exe::var::ultra::ultra_1255000 + static_cast<u32>(at); };
    const PlaneTypes types = planeTypes(e, plane);
    if (!types.anyMissile()) return false;                                   // WW2 planes, Ohka carriers: nothing of ours
    if (e.r32(field(offsetof(JetSelection, plane))) != plane) {                                     // the asm has not met this plane yet (its first HUD frame)
        x32::glog("plane missiles: key %u on %08X before the jet selection knows it", hit->action, plane);
        return true;
    }
    const int selected = types.find(e.r32(field(offsetof(JetSelection, rackClass))));
    const int pick = planePick(types, selected, hit->key);
    if (pick < 0) {
        sayOnPlane(hit->key == PlaneKey::Leave ? "WEAPON: ONLY MISSILES ON BOARD"
                   : hit->key == PlaneKey::Sam ? "WEAPON: NO AIR-TO-AIR MISSILE ON BOARD" : "WEAPON: NO AIR-TO-SURFACE MISSILE ON BOARD");
        return true;
    }
    const PlaneType& t = types.type[pick];
    e.w32(field(offsetof(JetSelection, rackClass)), t.cls);                                             // what releaseNext and the AAM lock read
    e.w32(field(offsetof(JetSelection, category)), asmCategoryOf(e, t.cls));
    e.w32(field(offsetof(JetSelection, emptySaid)), t.ammo > 0 ? 0 : 1);                                // "EMPTY" said (the asm does not say it again)
    e.w32(field(offsetof(JetSelection, firstAutoChoice)), 0);                                                 // the asm's first automatic choice is over: it would undo this one
    char name[64];
    nameOf(t, name, sizeof name);
    const std::string group = t.group == static_cast<u32>(WeaponGroup::Sam) ? "AAM" : "AGM", ammo = std::to_string(t.ammo);
    if (t.group) sayOnPlane(t.ammo > 0 ? playerText("WEAPON SELECTED: %1 %2 (%3) - 5 AGM 6 AAM G NEXT", {group, name, ammo})
                                       : playerText("WEAPON EMPTY: %1 %2 (%3) - 5 AGM 6 AAM G NEXT", {group, name, ammo}));
    else sayOnPlane(t.ammo > 0 ? playerText("WEAPON SELECTED: %1 (%2)", {name, ammo}) : playerText("WEAPON EMPTY: %1 (%2)", {name, ammo}));
    return true;
}
// the HUD line of the artillery group with kinds of shell: "^ARTILLERY  HE" (the player's choice), else the defaults of the guns ("APHE/HE")
const char* artilleryHudText(u32 screen) {
    if (!::scale_fire::settings().shells || weapons::groups::memory.r32(screen + at::screenGroup) != static_cast<u32>(WeaponGroup::Artillery)) return nullptr;
    const u32 unit = weapons::groups::memory.r32(screen + at::screenUnitCount) ? unitAt(weapons::groups::memory, screen, 0) : 0;
    if (!unit) return nullptr;
    const shell_kinds::Kind chosen = shell_kinds::chosenFor(weapons::groups::unitAtAddress(unit));
    shell_kinds::Kind shown[2] = {chosen, shell_kinds::kDefault};
    bool any = false;
    weapons::groups::forShellGuns(weapons::groups::unitAtAddress(unit), [&](auto&, auto, const shell_kinds::Family& f) {
        any = true;
        if (chosen != shell_kinds::kDefault) return;
        if (shown[0] == shell_kinds::kDefault) shown[0] = f.normal; else if (f.normal != shown[0] && shown[1] == shell_kinds::kDefault) shown[1] = f.normal;
    });
    if (!any || shown[0] == shell_kinds::kDefault) return nullptr;
    static char line[96];
    static constexpr char kGroup[] = "^ingame.selector_atrillery";              // the game's own word for the group ("Artillery"), in capitals
    strncpy_s(line, (shown[1] == shell_kinds::kDefault ? playerText("%1  %2", {kGroup, shell_kinds::nameOf(shown[0])})
                                                       : playerText("%1  %2/%3", {kGroup, shell_kinds::nameOf(shown[0]), shell_kinds::nameOf(shown[1])})).c_str(), _TRUNCATE);
    return line;
}
u32 artilleryHudLine(const void* screen, u32 stock) {
    const char* line = artilleryHudText(static_cast<u32>(reinterpret_cast<uintptr_t>(screen)));
    return line ? static_cast<u32>(reinterpret_cast<uintptr_t>(line)) : stock;     // a static of the program: below 4 GB like every guest address
}
const char* missileHudText(u32 screen) {
    const u32 group = weapons::groups::memory.r32(screen + at::screenGroup);
    if (!isMissileGroup(group)) return nullptr;
    const u32 unit = weapons::groups::memory.r32(screen + at::screenUnitCount) ? unitAt(weapons::groups::memory, screen, 0) : 0;
    const char* line = missileLine(weapons::groups::memory, unit, group);
    static char said[192];
    // logged when it changes, not for every second of the count
    const auto isOther = [](const char* a, const char* b) {
        for (;; ++a, ++b) {
            while (*a >= '0' && *a <= '9') ++a;
            while (*b >= '0' && *b <= '9') ++b;
            if (*a != *b) return true;
            if (!*a) return false;
        }
    };
    if (line && isOther(line, said)) { strncpy_s(said, line, _TRUNCATE); x32::glog("weapon groups: HUD line \"%s\"", ::text::inEnglish(line).c_str()); }
    return line;
}
}  // namespace weapon_groups
extern "C" const x32::Fn k3a_00545F50 = &x32::FnT<decltype(&::weapons::groups::copyPlain)>::adapt<x32::CC_THISCALL, &::weapons::groups::copyPlain>; extern "C" void k3_00545F50(x32::Cpu& c) { k3a_00545F50(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_005467B0 = &x32::FnT<decltype(&::weapons::groups::resize)>::adapt<x32::CC_THISCALL, &::weapons::groups::resize>; extern "C" void k3_005467B0(x32::Cpu& c) { k3a_005467B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_005470C0 = &x32::FnT<decltype(&::weapons::groups::release)>::adapt<x32::CC_THISCALL, &::weapons::groups::release>; extern "C" void k3_005470C0(x32::Cpu& c) { k3a_005470C0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00548410 = &x32::FnT<decltype(&::weapons::groups::step)>::adapt<x32::CC_THISCALL, &::weapons::groups::step>; extern "C" void k3_00548410(x32::Cpu& c) { k3a_00548410(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_005484F0 = &::weapons::groups::updateScreen; extern "C" void k3_005484F0(x32::Cpu& c) { k3a_005484F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00549430 = &x32::FnT<decltype(&::weapons::groups::rebind)>::adapt<x32::CC_THISCALL, &::weapons::groups::rebind>; extern "C" void k3_00549430(x32::Cpu& c) { k3a_00549430(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00954210 = &::weapons::groups::acceptsGun; extern "C" void k3_00954210(x32::Cpu& c) { k3a_00954210(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_009542B0 = &x32::FnT<decltype(&::weapons::groups::hasGroup)>::adapt<x32::CC_THISCALL, &::weapons::groups::hasGroup>; extern "C" void k3_009542B0(x32::Cpu& c) { k3a_009542B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00545550 = &x32::FnT<decltype(&::weapons::groups::end<13557104>)>::adapt<x32::CC_THISCALL, &::weapons::groups::end<13557104>>; extern "C" void k3_00545550(x32::Cpu& c) { k3a_00545550(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00545600 = &x32::FnT<decltype(&::weapons::groups::end<13557128>)>::adapt<x32::CC_THISCALL, &::weapons::groups::end<13557128>>; extern "C" void k3_00545600(x32::Cpu& c) { k3a_00545600(c); }   // K3 direct target (batch 6: adapter of this module)
