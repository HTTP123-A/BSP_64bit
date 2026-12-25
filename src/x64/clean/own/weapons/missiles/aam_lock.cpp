#include "own/planes/airframe.h"
// aam_lock.cpp - the air-to-air lock of the player's jet in the game (aam_lock.h has the logic and the looks).
// Goes ROUND the HUD of the plane (609BD0 HudPlaneScreen_UpdateInstruments, game thread, every frame; put on by aam_lock_install like the
// missile symbols of missile_map.cpp). After the game has placed its crosses:
//   - the AAM in hand: the jet aims (plane +900h in 4..7, Shift) and the rack of the selected weapon (WPNCYCLE6 word 125500Ch; none on a plane
//     without weapon groups: any rack) holds a Missile shot whose vehicle is a row of aam::kAirToAir;
//   - the enemy aircraft: what the jet's side knows of the flying (knowledge +DE8h, the list flak shells use), alive, hostile, planes;
//   - aam::step -> the rocket cross (the reticle the game shows for this weapon) in the colour of the state, a box (a clone of the rocket group's
//     cross_H_Icon) on the target, the tones (effects 716 / 714 at the jet);
//   - aam::publish: the plane and its locked unit number for the launch (racks.cpp).
// Module switch: missile_flight (the same as the missile's guidance and map symbols).
#include <cmath>
#include "../../shared/game.h"
#include "../../shared/containers.h"
#include "../../exe/addresses.h"
#include "../racks/racks_types.h"
#include "../clock.h"
#include "../game_types.h"   // weapon_cpp::Actor::networkId (Actor+174h)
#include "../missile_kind.h"
#include "aam_lock.h"
#include "own/shared/mission_end.h"

namespace x32 { void glog(const char* format, ...); }
namespace effects { bool loadedEffect(void* kindSlot, int number); }   // own/effects/part_kinds.cpp: Effects[number] if this mission loaded it
namespace weapon_groups { bool planeMissileKeys(uint32_t plane); }   // parts/weapon_groups.cpp: keys 5 / 6 / G (3, 1 / 2) of the player's plane
namespace weapons::missile::aam {
namespace {
using namespace weapons::racks;
using game::Counted; using game::CountedObject;

// ---- the HUD of the plane (h606c60_types.h HudPlaneScreen_LoadLayout, xplanes609bd0_lc1g_types.h)
enum CrossWeapon { kCrossGuns = 0, kCrossRocket = 1 };                     // crosses[weapon]: the groups of GUI_cross_all in loadCrosses order
enum Cross { kNormal = 0, kFriend = 1, kHit = 2, kHitFriend = 3, kLead = 4 };
struct PlaneHudView {
    u8 unknown000[0x0C];
    u32 crossPage;                                                        // +0Ch GUI_cross_all
    u32 crosses[6][5];                                                    // +10h widgets, 0 = none
    u8 unknown088[0x168 - 0x88];
    u32 plane;                                                            // +168h the plane shown
    u8 unknown16C[0x190 - 0x16C];
    u8 shown;                                                             // +190h: what the game gives every cross it shows
};
static_assert(offsetof(PlaneHudView, crosses) == 0x10 && offsetof(PlaneHudView, plane) == 0x168 && offsetof(PlaneHudView, shown) == 0x190);
constexpr Cross kReticleCrosses[] = {kNormal, kLead};                     // the rocket crosses that are the reticle (rocket.tga)
constexpr Cross kBoxTemplate = kHit;                                       // the box: a clone of rocket_effective.tga
constexpr int kSlotSetVisible = 13, kSlotSetColor = 20;                    // GuiWidget table (missile_map.cpp)
constexpr s32 kOnScreen = 7;                                               // Camera_ProjectWorldToScreen: the point is in the picture
constexpr float kGroupMiddle = 0.25f;                                      // a cross's place in its group = picture point + 0.25 (609BD0)

// ---- the plane and what its side knows (views of the game's memory)
struct AimingPlaneView { u8 unknown000[0x900]; s32 aimMode; };             // 4..7 = the bomb / aim modes of Shift (wpn.cpp Legacy32_Plane::mode)
struct SideView { u8 unknown000[0x54]; s32 side; };                        // Actor: 0 Allied, 1 Axis, 2 Neutral
struct SideKnowledgeView { u8 unknown000[0xDE8]; u32 flying; };            // the flying units it knows (weapon_cpp::SideKnowledge)
struct SeenNodeView { u32 unknown00, next, seen; };
struct SeenUnitView { u32 unknown00, unit; };
static_assert(offsetof(AimingPlaneView, aimMode) == 0x900 && offsetof(SideView, side) == 0x54 && offsetof(SideKnowledgeView, flying) == 0xDE8);
constexpr s32 kFirstAimMode = 4, kLastAimMode = 7;
constexpr int kMostContacts = 96;
template <class T> const T& view(u32 address) { return *reinterpret_cast<const T*>(static_cast<uintptr_t>(address)); }
Entity* entityAt(u32 address) { return reinterpret_cast<Entity*>(static_cast<uintptr_t>(address)); }
s32 sideOf(u32 actor) { return view<SideView>(actor).side; }
V3 v3(const Vec3& v) { return {v.x, v.y, v.z}; }

// the AAM a rack holds now (its loaded shot class is a Missile of an air-to-air vehicle), null = none
const Spec* aamOf(const Gun* rack) {
    const Ammunition* ammunition = rack ? rack->ammunition.get() : nullptr;
    const u8* cls = ammunition ? reinterpret_cast<const u8*>(ammunition->shot.get()) : nullptr;
    if (!cls || reinterpret_cast<const ShotClass*>(cls)->kind != kMissileShot) return nullptr;
    const u32 vehicle = *reinterpret_cast<const u32*>(cls + kVehicleAt);
    return vehicle ? specOf(global<s32>(vehicle + kVehicleIdAt)) : nullptr;
}
// the AAM of the selected weapon (jets with weapon groups), else of any rack; carries = some rack holds an AAM
const Spec* aamInHand(const Plane* plane, bool& carries) {
    const JetSelection& jet = global<JetSelection>(exe::var::ultra::ultra_1255000);   // the asm's jet selection (missile_kind.h)
    const u32 selected = jet.plane == addressOf(plane) ? jet.rackClass : 0;
    const Spec* any = nullptr;
    carries = false;
    for (s32 i = 0; i < game::planes::bayOf(plane).count && i < game::limits::kRacksPerPlane; ++i) {
        const Gun* rack = game::planes::bayOf(plane).rack<Gun>(i);
        const Spec* spec = aamOf(rack);
        if (!spec) continue;
        carries = true;
        if (selected && rack->cls.address == selected) return spec;
        if (!any) any = spec;
    }
    return selected ? nullptr : any;
}
bool aims(const Plane* plane) {
    const s32 mode = view<AimingPlaneView>(addressOf(plane)).aimMode;
    return mode >= kFirstAimMode && mode <= kLastAimMode;
}
// the enemy aircraft alive that the plane's side knows of
int contactsOf(Entity* me, Contact* out, int max) {
    const s32 side = sideOf(addressOf(me));
    const u32 knowledge = call<u32>(exe::fn::entity::knowledgeOf, side);
    int n = 0;
    for (u32 node = knowledge ? view<SideKnowledgeView>(knowledge).flying : 0; node && n < max; node = view<SeenNodeView>(node).next) {
        const u32 seen = view<SeenNodeView>(node).seen, unit = seen ? view<SeenUnitView>(seen).unit : 0;
        Entity* e = entityAt(unit);
        if (!e || e == me || !e->isActive || e->isDead || e->isDying || e->isLeaving || !e->isKindOf(kinds::kPlane)) continue;
        if (!callRegisters<s32>(exe::fn::entity::areHostile, side, sideOf(unit))) continue;
        out[n++] = Contact{unit, static_cast<s32>(reinterpret_cast<const weapon_cpp::Actor*>(e)->networkId), v3(positionOf(e))};
    }
    return n;
}

// ---- tones: the effect only when this mission loaded it (isSure 0: never made here, memory bsp-effect-preload)
bool play(s32 effect, const Vec3& where, const Vec3& along = {0.0f, 0.0f, 0.0f}) {
    Counted<CountedObject> kind{};
    ::effects::loadedEffect(&kind, effect);
    if (!kind) return false;
    callRegisters(exe::fn::shot::endEffect, &kind, &where, {&along});
    kind.set(nullptr);
    return true;
}

// ---- widgets
void setVisible(u32 widget, bool on) { if (widget) callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetVisible, {on ? 1 : 0}); }
void setColour(u32 widget, const Colour& c) { if (widget) callVirtual(reinterpret_cast<void*>(static_cast<uintptr_t>(widget)), kSlotSetColor, {&c}); }
struct Box { u32 screen = 0, page = 0, widget = 0; bool coloured = false; };   // the box of one HUD page; a new mission makes a new page
Box g_box;
Lock g_lock;
int g_logged = 0;
constexpr int kLogLines = 200;
// the page goes with its mission and the next one may stand at its address: the test of updateHud would then keep the freed box
const game::mission_end::Registered kMissionEnd("aam lock", +[] { g_box = Box{}; g_lock = Lock{}; publish(0, 0, -1.0f); });

void showReticle(const PlaneHudView* hud, const Colour& c) { for (Cross k : kReticleCrosses) setColour(hud->crosses[kCrossRocket][k], c); }
void hideBox() { setVisible(g_box.widget, false); }
// the box on the target's place in the picture, as 609BD0 places its crosses
void placeBox(const PlaneHudView* hud, const Look& look, bool show, const V3& target) {
    if (!show) { hideBox(); return; }
    if (!g_box.widget) {
        const u32 templ = hud->crosses[kCrossRocket][kBoxTemplate] ? hud->crosses[kCrossRocket][kBoxTemplate] : hud->crosses[kCrossRocket][kNormal];
        if (!templ) return;
        g_box.widget = call<u32>(exe::fn::widget::clone, templ, {0});
        if (!g_box.widget) return;
    }
    const Vec3 world{target.x, target.y, target.z};
    float picture[8] = {};
    if (callRegisters<s32>(exe::fn::camera::BSP_Camera_ProjectWorldToScreen, &world, picture, {1, 1}) != kOnScreen) { hideBox(); return; }
    const float x = picture[0] + kGroupMiddle, y = picture[1] + kGroupMiddle;
    call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, g_box.widget, {x, y});
    setColour(g_box.widget, look.box);
    setVisible(g_box.widget, true);
}

void log(const Spec& spec, const char* what) {
    if (g_logged >= kLogLines) return;
    ++g_logged;
    x32::glog("AAM lock: %s %s target %d at %.0f m", spec.name, what, g_lock.number, g_lock.distance);
}

void updateHud(u32 screen) {
    const auto* hud = reinterpret_cast<const PlaneHudView*>(static_cast<uintptr_t>(screen));
    if (hud && hud->plane) ::weapon_groups::planeMissileKeys(hud->plane);   // keys 5 / 6 / G of the jet first: the lock below sees the new choice
    if (!hud || !hud->crossPage) return;
    if (g_box.screen != screen || g_box.page != hud->crossPage) g_box = Box{screen, hud->crossPage, 0, false};   // the old page is gone with its clone
    Plane* plane = reinterpret_cast<Plane*>(static_cast<uintptr_t>(hud->plane));
    const float now = ::weapons::gameTime();
    bool carries = false;
    const Spec* spec = plane && !plane->isDead ? aamInHand(plane, carries) : nullptr;
    const bool active = spec && aims(plane);
    static Contact contacts[kMostContacts];
    const int count = active ? contactsOf(plane, contacts, kMostContacts) : 0;
    Eye eye{};
    if (active) {
        const auto& world = worldOf(plane);
        eye = {v3(world.place), v3(world.forward)};
    }
    const Status before = g_lock.status;
    const Cue cue = step(g_lock, spec, active, eye, contacts, count, now);
    if (plane && carries) publish(hud->plane, g_lock.status == Status::Locked ? g_lock.number : 0, now);
    if (cue.locked) log(*spec, "LOCKED");
    if (cue.lost) log(*spec, "LOST");
    if (cue.lockTone || cue.acquireTick) play(cue.lockTone ? kLockToneEffect : kAcquireTickEffect, positionOf(plane));
    const Look& look = lookOf(g_lock.status);
    if (g_lock.status != Status::Off || g_box.coloured) showReticle(hud, look.reticle);   // Off once more: the game's white back
    g_box.coloured = g_lock.status != Status::Off;
    placeBox(hud, look, hud->shown && look.boxShown && (!look.boxBlinks || blinkOn(now)), g_lock.place);
    if (before == Status::Off && g_lock.status != Status::Off) log(*spec, "SEARCH");
}

// ---- round the HUD of the plane (thiscall, ret 0Ch). Put on after the table is final, as missile_map.cpp
x32::Fn g_instrumentsNext = nullptr;
void instruments(x32::Cpu& c) {
    const u32 screen = c.ecx;
    g_instrumentsNext(c);
    const u32 eax = c.eax, ecx = c.ecx, edx = c.edx;
    updateHud(screen);
    c.eax = eax;
    c.ecx = ecx;
    c.edx = edx;
}
}  // namespace
void forgetBox() { g_box = Box{}; }                                       // the mission's screens go: missile_map.cpp forgetWidgets
// the same start for an effect of another feature (ships/heel.cpp bow spray, [heel] spray=1); false: this mission did not load it
bool playEffect(s32 effect, const ::game::Vec3& where, const ::game::Vec3& along) { return play(effect, where, along); }
}  // namespace weapons::missile::aam

namespace x32 {
bool rep_on(const char* module, u32 va);                                  // replace.cpp: the switch of a module at an address
// replace_install() calls it after the last row is in the table (clean\replace.cpp). Twice is harmless: the second call finds its own wrap.
void aam_lock_install() {
    using namespace weapons::missile::aam;
    if (!rep_on("missile_flight", ::game::exe::fn::plane::instruments)) { glog("aam_lock: off (missile_flight=0)"); return; }
    const Fn f = wrap_fn(::game::exe::fn::plane::instruments, &instruments);
    if (f && f != &instruments) g_instrumentsNext = f;
    if (!g_instrumentsNext) { if (f) wrap_fn(::game::exe::fn::plane::instruments, f); glog("aam_lock: no HudPlaneScreen_UpdateInstruments to wrap: no AAM lock"); return; }
    glog("aam_lock: AAM lock on the HUD of the plane (609BD0), %d air-to-air missiles", static_cast<int>(sizeof(kAirToAir) / sizeof(*kAirToAir)));
}
}  // namespace x32
extern "C" int x64_keep_aam_lock() { return 1; }
