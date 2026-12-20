// weapon_groups.cpp - the player's choice of weapons on a ship, bomber or boat: group 1 to 7 of the guns of his unit (and of the boats of a formation), and the screens that show them.
// What a group is (keys, roles, sights, which guns) is the table of weapon_groups.h; this file puts its functions in the game's places.
#include "../../shared/owners.h"
#include "../racks/racks_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../../shared/strings.h"
#include "weapon_groups.h"
#include "target_pick.h"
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
    if (UnitWatcher* slot = list->items.get() + list->count; addressOf(slot)) beginUnit(slot, from->unit.get());   // 546779: placement new tests the place
    ++list->count;
}
void resize(UnitList* list, s32 wanted) {
    if (wanted > list->capacity) reserve(list, wanted);
    for (s32 i = list->count; i < wanted; ++i)
        if (UnitWatcher* slot = list->items.get() + i; addressOf(slot)) beginUnit(slot, nullptr);              // placement new tests the place, as append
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

// ---- the missile groups in the game's own functions (thiscall; x32::core_fn = the game's version)
constexpr u32 kAcceptsGun = game::exe::fn::unit::gunAimAcceptsDevice, kApplyAim = game::exe::fn::unit::applyGunAim, kUpdateScreen = game::exe::fn::weaponGroups::update;
// 00954210 Unit_GunAimMessageAcceptsDevice(type, gun), ret 8: a missile launcher answers no stock group (it is in group 6 / 7)
void acceptsGun(x32::Cpu& c) {
    if (const u32 gun = x32::m32(c.esp + 8))
        if (const int answer = weapon_groups::missileAccepts(memory, gun); answer >= 0) {
            c.eax = (c.eax & ~0xFFu) | static_cast<u32>(answer);
            c.esp += 12;
            return;
        }
    x32::core_fn(kAcceptsGun)(c);
}
// 00959C20 Unit_ApplyGunAimMessage(message), ret 4: group 6 / 7 = one missile per press of fire (weapon_groups.h fireMissile), else the game's
u32 g_heldLogged = 0;
void applyAim(x32::Cpu& c) {
    const u32 stack = c.esp, unit = c.ecx, message = x32::m32(c.esp + 4), group = x32::m32(message + weapon_groups::at::messageGroup);
    if (!weapon_groups::isMissileGroup(group)) {
        weapon_groups::leaveMissileGroups(memory, unit);
        x32::core_fn(kApplyAim)(c);
        return;
    }
    const u32 edx = c.edx;
    const bool pressed = memory.r8(message + weapon_groups::at::messageFirePressed) != 0;
    const u32 gun = weapon_groups::fireMissile(memory, unit, message, group);
    const s32 type = weapon_groups::chosenType(memory, unit, group);
    if (gun) x32::glog("weapon groups: fire group %u type %d launcher %08X target %08X%s", group, type, gun, weapon_groups::missileTarget(memory, unit, group),
                       pressed ? "" : " (held cell loaded)");
    else if (pressed && g_heldLogged < 64) {
        ++g_heldLogged;
        x32::glog("weapon groups: fire group %u type %d: no cell loaded, held for the player %.0f s", group, type, weapons::missile::kHoldSeconds);
    }
    c.ecx = unit;
    c.edx = edx;
    c.esp = stack + 8;
}
// 005484F0 HudWeaponGroupScreen_Update: keys 5 / 6 choose group 6 / 7, the same key again or G the next missile type; then the game's update
void missileKeys(u32 s) {
    using weapon_groups::at::screenUnitCount;
    if (!memory.r32(s + 0x40) || !memory.r32(s + screenUnitCount)) return;   // the first tests of 5484F0
    const u32 lead = weapon_groups::unitAt(memory, s, 0);
    if (!lead || !memory.r32(weapon_groups::calls::player) || !weapon_groups::callAl(memory, weapon_groups::calls::isMine, lead, {0})) return;
    const u32 game = memory.r32(weapon_groups::calls::gameSession);
    const auto pressed = [&](u32 action) { return weapon_groups::callAl(memory, weapon_groups::calls::wasPressed, game, {action}) != 0; };
    const u32 current = memory.r32(s + weapon_groups::at::screenGroup);
    for (const weapon_groups::GroupRow& r : weapon_groups::kGroups)
        if (weapon_groups::isMissileGroup(static_cast<u32>(r.group)) && pressed(r.keyAction)) {
            if (current == static_cast<u32>(r.group)) weapon_groups::cycleType(memory, s, current);
            else weapon_groups::selectGroup(memory, s, static_cast<s32>(r.group));
            x32::glog("weapon groups: key %u -> group %u, type %d", r.keyAction, memory.r32(s + weapon_groups::at::screenGroup),
                      weapon_groups::chosenType(memory, lead, memory.r32(s + weapon_groups::at::screenGroup)));
            return;
        }
    if (weapon_groups::isMissileGroup(current) && pressed(weapon_groups::kCycleMissileAction)) {
        weapon_groups::cycleType(memory, s, current);
        x32::glog("weapon groups: G -> group %u, type %d", current, weapon_groups::chosenType(memory, lead, current));
    }
}
// key X: the unit under the crosshair becomes the target (target_pick.h; right click still cycles)
void pickKey() {
    const u32 game = memory.r32(weapon_groups::calls::gameSession);
    if (!game || !weapon_groups::callAl(memory, weapon_groups::calls::wasPressed, game, {target_pick::kPickAction})) return;
    target_pick::OrderRecord record{};
    const u32 target = target_pick::pickUnderCrosshair(memory, addressOf(&record));
    x32::glog("target pick: X -> %08X", target);
}
void updateScreen(x32::Cpu& c) {
    const u32 ecx = c.ecx, edx = c.edx;
    pickKey();
    missileKeys(ecx);
    c.ecx = ecx;
    c.edx = edx;
    x32::core_fn(kUpdateScreen)(c);
}
void release(Screen* s) {                                                 // the player leaves: the guns are the crew's again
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
bool isMissileLauncher(u32 gun) { return missileGroupOf(weapons::groups::memory, gun) != 0; }
const char* missileHudText(u32 screen) {
    const u32 group = weapons::groups::memory.r32(screen + at::screenGroup);
    if (!isMissileGroup(group)) return nullptr;
    const u32 unit = weapons::groups::memory.r32(screen + at::screenUnitCount) ? unitAt(weapons::groups::memory, screen, 0) : 0;
    const char* line = missileLine(weapons::groups::memory, unit, group);
    static char said[96];
    if (line && std::strcmp(line, said) != 0) { strncpy_s(said, line, _TRUNCATE); x32::glog("weapon groups: HUD line \"%s\"", line); }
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
