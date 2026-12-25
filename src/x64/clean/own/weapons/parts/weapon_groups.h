// weapon_groups.h - the weapon groups of the player's ship (keys 1..6, the HUD line, the sights, the gun roles) in one place: the table kGroups.
// Before it, the same knowledge sat in nine functions of the game, each with its own switch on 0..5 (MOD\docs\MISSILE_GROUPS_5_6.md section 6).
// Groups 6 (anti-ship / land attack missiles) and 7 (SAM) are ours: the missile launchers leave groups 2..4 and are chosen by type (G / the key again).
// The functions (rows in weapon_groups.cpp):
//   00548410 StepGroup, 005484B0 SelectGroup, 00545370 / 00545B80 / 00545E50 who holds a group, 009542B0 Unit_HasWeaponGroup,
//   00545410 SetUnitGroupRoles, 00548300 UpdateGroupSight; 00954210 / 00959C20 the gun-aim message (missile filter); 005484F0 keys 5 / 6 / G;
//   the names of 008BE2F0 GetPlayerActWeapon and the HUD line of 00648C20.
// Proved offline against the machine code (transcriptions and the 32-bit ports): clean/tests/weapon_groups (run.py). In the game: the flight msl3
// (groups 6 and 7 of a ship, two missiles each) passed on B10.107, B20.2, B20.33, B20.53 and B20.7. Planes (keys 5 / 6 / G on the player's jet,
// planeMissileKeys) and the submarine key 5 (smartweapons.lua) came 23.12: offline only until their flight (tools/win4060/flights).
//
// Style: template <class E> on an environment (e.r8 / r32 / rf / w32, e.call(fn, ecx, args, n, kind).eax), so the same code runs in the game
// (weapon_groups.cpp: GameMemory) and in the offline test (a fake world that records every call).
#pragma once
#include "../../shared/owners.h"
#include "../../shared/player_text.h"
#include "../../shared/exe_fields.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <initializer_list>
#include <iterator>
#include <map>
#include <string>
#include "weapon_group_ids.h"
#include "../../exe/addresses.h"
#include "../aa/aa_settings.h"
#include "../missile_kind.h"
#include "../../mission/worlds_ended.h"
#include "../missiles/player_shot.h"

namespace weapon_groups {
using u8 = uint8_t;
using u32 = uint32_t;
using s32 = int32_t;

// ---- the game's functions and places used here (names from src/game/exe/exe.tsv, made into own/exe/addresses.h)
namespace calls {
namespace fn = game::exe::fn;
constexpr u32 anyUnitHasGroup = fn::weaponGroups::anyUnitHasGroup, setAllGroupRoles = fn::weaponGroups::setAllGroupRoles, showAaHint = fn::weaponGroups::showAaHint;
constexpr u32 layoutSights = fn::weaponGroups::layoutSights, clearSights = fn::weaponGroups::leaveView, hasWeaponGroup = fn::unit::hasWeaponGroup;
constexpr u32 roleOpenToSlot = fn::unit::roleOpenToSlot, sendRoleTransfer = fn::message::sendRole, refreshPose = fn::entity::refreshWorld;
constexpr u32 isMine = fn::unit::isLocalPlayersRole, isAntiAir = fn::gun::isAntiAir, isArtillery = fn::gun::isArtillery;
constexpr u32 shallowEnoughToEngage = fn::submarine::tubesCanFire, wasPressed = fn::input::actionPressed;
constexpr u32 gameSession = owners::gamePlace(), player = owners::playerObjectPlace();   // gameSession is also the object of wasPressed
}  // namespace calls

enum class UnitRule : u8 { Always, Never, Guns };                 // 9542B0: group 0 is always there, group 1 never on a unit
enum class Depth : u8 { Any, NotDeep, Shallow };                  // submarines: AA / guns not below -3 m; torpedoes only when shallow enough
enum class GunTest : u8 { None, AntiAir, Artillery, Function7, Function8or9, Missile };
constexpr s32 kSightNone = -1, kSightClear = -2;                  // 548300: no call / clear the sights (group 0)
// 5484F0: the crosshair of the group (widget set +5Ch + 14h*set of the screen, laid out by 546A20: 0 AA, 1 artillery, 2 torpedo, 3 depth charge, 4 rocket)
enum class Crosshair : u8 { Plain, Artillery, Torpedo, DepthCharge };
// 5484F0: what the group does besides aiming: LShift + fire on artillery = go to a plane launched by the ship; fire held on torpedoes =
// follow the torpedo; depth charges = the orbit view while firing
enum class FireExtra : u8 { None, LaunchedPlane, FollowTorpedo, DepthChargeView };

struct GroupRow {
    WeaponGroup group;
    const char* luaRole;        // GetPlayerActWeapon (table E0CFC4 of the game)
    const char* hudText;        // the HUD weapon line (639230), a lockit key; torpedoes add their stock there
    u32 keyAction;              // input action that selects it (Inputs.lua IC_GUNC_*), 0 = none
    s32 sight;                  // LayoutSightsForKind argument, or kSightNone / kSightClear
    u32 roleBits;               // roles the player takes with the group (SendRoleTransfer, 9 bits on the network)
    u32 ownerField;             // Unit field: who holds those roles (9 = nobody); 0 = no check
    u32 openRole;               // role asked with Unit_IsRoleOpenToSlot when another player holds it; 0 = do not ask
    u32 serveRoles;             // 00545370 / 00545E50: the roles (bit = role number) one of which the player must hold to steer the group; 0 = always
    UnitRule unitRule;
    Depth depth;
    GunTest gunTest;
    Crosshair crosshair;
    FireExtra fireExtra;
};

constexpr GroupRow kGroups[kWeaponGroupCount] = {
    {WeaponGroup::None, "look", "ingame.selector_noweapon", 0, kSightClear, 0, 0, 0, 0, UnitRule::Always, Depth::Any, GunTest::None, Crosshair::Plain, FireExtra::None},
    {WeaponGroup::AaGun, "aarole", "ingame.selector_aagun", 0, kSightNone, 4, 0, 0, 1u << 2, UnitRule::Never, Depth::Any, GunTest::None, Crosshair::Plain, FireExtra::None},
    {WeaponGroup::AntiAir, "aaflakrole", "ingame.selector_aaflak", 156, 5, 12, 0x194, 2, (1u << 2) | (1u << 3), UnitRule::Guns, Depth::NotDeep, GunTest::AntiAir, Crosshair::Plain, FireExtra::None},
    {WeaponGroup::Artillery, "artilleryrole", "ingame.selector_atrillery", 157, 2, 16, 0x198, 0, 1u << 4, UnitRule::Guns, Depth::NotDeep, GunTest::Artillery, Crosshair::Artillery, FireExtra::LaunchedPlane},
    {WeaponGroup::Torpedo, "torpedorole", "ingame.selector_torpedo", 158, 7, 32, 0x19C, 0, 1u << 5, UnitRule::Guns, Depth::Shallow, GunTest::Function7, Crosshair::Torpedo, FireExtra::FollowTorpedo},
    {WeaponGroup::DepthCharge, "depthchargerole", "ingame.selector_depthcharge", 159, 9, 128, 0x1A4, 0, 1u << 7, UnitRule::Guns, Depth::Any, GunTest::Function8or9, Crosshair::DepthCharge, FireExtra::DepthChargeView},
    // ours: no role bits (the network has none left: in multiplayer the choice is local), no owner field; HUD text "^..." = shown as written (A9F4B0)
    {WeaponGroup::AntiShip, "asmrole", "^ANTI-SHIP", kAntiShipAction, kSightClear, 0, 0, 0, 0, UnitRule::Guns, Depth::NotDeep, GunTest::Missile, Crosshair::Plain, FireExtra::None},
    {WeaponGroup::Sam, "samrole", "^SAM", kSamAction, kSightClear, 0, 0, 0, 0, UnitRule::Guns, Depth::NotDeep, GunTest::Missile, Crosshair::Plain, FireExtra::None},
};

constexpr const GroupRow* rowOf(s32 group) { return group >= 0 && group < kWeaponGroupCount ? &kGroups[group] : nullptr; }

constexpr bool isNone(u32 group) { return group == (u32)WeaponGroup::None; }
constexpr bool isMissileGroup(u32 group) { return group == (u32)WeaponGroup::AntiShip || group == (u32)WeaponGroup::Sam; }

// ---- places in the objects of the game (one name each, used by every function below)
namespace at {
constexpr u32 screenUnits = 0x20, screenUnitCount = 0x24, screenActive = 0x40, screenGroup = 0x44;   // HudWeaponGroupScreen
constexpr u32 entrySize = 0x18, entryUnit = 0x14;                                                   // one entry of screenUnits
constexpr u32 unitFirstGun = 0x48, gunNext = 0x44, gunClass = 0x3F4, classFunction = 0x80;         // Unit / Gun / DeviceClass
constexpr u32 unitPoseFresh = 0xC8, unitHeight = 0x100, sessionLocalSlot = 0x18EC;
constexpr u32 slotIsKindOf = 0x5C;                                                                  // vtable slot: IsKindOf(kind)
constexpr u32 kindSubmarine = 8, kindGun = 0x20, nobody = 9;
// a missile = the gun's first ammunition shoots a DummyKamikazePlane (shot class +8 = 0Dh, set by its factory 6EA7F0) or a Missile (14h, ours)
// whose vehicle is a missile; where each keeps its vehicle: weapons::missile::kVehicleFields
constexpr u32 classAmmunition = 0x74, ammunitionShot = 0x34, shotKind = 8;                            // GunClass / Ammunition / ShotClass
constexpr u32 vehicleClassId = weapons::missile::kVehicleIdAt, vehicleClassName = 0x54;                                        // VehicleClass: Lua id, Ptr32<char> name
}  // namespace at

// ---- missiles. The vehicle classes of the mod (scripts\global\smartweapons.lua SmartMissile / SamProfiles, MOD design annex A).
// Ohka (156) and Funryu (370) are DummyKamikazePlanes too but piloted bombs: kamikaze planes, never a missile group (owner 23.12), on a ship or
// a plane; missileGroupOfClass / planeGroupOfClass say so first, whatever the lists below hold.
constexpr s32 kPilotedBombs[] = {156, 370};
constexpr bool isPilotedBomb(s32 id) { for (s32 m : kPilotedBombs) if (m == id) return true; return false; }
constexpr s32 kAntiShipMissiles[] = {970, 972, 980, 981, 983, 994, 995, 1000, 1001, 1013, 1014, 1015};
constexpr s32 kSamMissiles[] = {973, 997, 998};
constexpr s32 kAirMissiles[] = {1000, 1001, 1010, 1011, 1026, 1029};   // released by planes (AGM-109/Kh-55 air, AAMs): no ship group, not SAM targets
constexpr u32 missileGroupOfClass(s32 id) {
    if (isPilotedBomb(id)) return 0;
    for (s32 m : kAntiShipMissiles) if (m == id) return (u32)WeaponGroup::AntiShip;
    for (s32 m : kSamMissiles) if (m == id) return (u32)WeaponGroup::Sam;
    return 0;
}
// the VehicleClass the gun launches, 0 = it launches no vehicle (not a DummyKamikazePlane / Missile). Reads memory only (no call of the game).
template <class E> inline u32 missileVehicleOf(E& e, u32 gun) {
    const u32 cls = e.r32(gun + at::gunClass);
    const u32 ammo = cls ? e.r32(cls + at::classAmmunition) : 0;
    const u32 shot = ammo ? e.r32(ammo + at::ammunitionShot) : 0;
    const int64_t field = shot ? weapons::missile::vehicleFieldOf((s32)e.r32(shot + at::shotKind)) : -1;
    return field < 0 ? 0 : e.r32(shot + (u32)field);
}
// its Lua id, -1 = none
template <class E> inline s32 missileClassOf(E& e, u32 gun) { const u32 vehicle = missileVehicleOf(e, gun); return vehicle ? (s32)e.r32(vehicle + at::vehicleClassId) : -1; }
// ---- SAM targets (group 7; item 2 of section 7). A missile in flight is, after its first topSpeed seconds, a one-plane squadron whose
// VehicleClass (Unit +538h, id +70h) is the missile and whose kind is 23 (kamikazeIs 0x9534A0; the asset Type of every missile is "Kamikaze",
// checked by the test). Simple priority, nothing optimised: an incoming anti-ship missile (or a manned kamikaze such as Ohka) first, then
// planes; other missiles (SAMs, AAMs) are no targets. The game's own AA rank table already puts kind 23 first (targetOrders 0xE092C8).
enum class SamTarget : u8 { No = 0, Plane = 1, Missile = 2 };            // the number = the priority
namespace at {
constexpr u32 unitClass = 0x538, kindUnit = 5, kindShip = 6, kindPlane = 15, kindKamikaze = 23, kindSquadron = 24;
constexpr u32 squadronLeader = 0x3D0;   // Squadron: planes[0] (ai/units.h)
}  // namespace at
constexpr bool isListed(const s32* first, const s32* last, s32 id) { for (; first != last; ++first) if (*first == id) return true; return false; }
constexpr bool isOtherMissile(s32 id) {
    return isListed(std::begin(kSamMissiles), std::end(kSamMissiles), id) || isListed(std::begin(kAirMissiles), std::end(kAirMissiles), id);
}
template <class E> inline u32 missileGroupOf(E& e, u32 gun) { const s32 id = missileClassOf(e, gun); return id < 0 ? 0 : missileGroupOfClass(id); }

// ---- the player's plane (owner 23.12: aircraft missiles in the same 5 / 6 / G scheme). A plane has no group screen: its weapons are the types
// of its racks (BombRack / MultipleBombRack; one type = one DeviceClass, as the asm WPNCYCLE6 counts them), and the type it releases is the
// selection word of that asm (125500Ch, read by planes/plane_step.cpp releaseNext and missiles/aam_lock.cpp). Group 6 = its air-to-surface
// missiles, 7 = its air-to-air missiles; bombs, rockets, torpedoes and the piloted bombs (Ohka, Funryu) are in no missile group. A plane with
// no missile (every WW2 plane) has no group: its keys change nothing. Pure memory reads; weapon_groups.cpp planeMissileKeys writes the choice.
constexpr s32 kAirToAirMissiles[] = {1010, 1011, 1026, 1029};          // AIM-9, R-33, AIM-54, AIM-120C (aam_lock.h kAirToAir + the Phoenix)
constexpr u32 planeGroupOfClass(s32 id, bool missileShot) {
    if (id < 0 || isPilotedBomb(id)) return 0;
    if (isListed(std::begin(kAirToAirMissiles), std::end(kAirToAirMissiles), id)) return (u32)WeaponGroup::Sam;
    if (missileShot || isListed(std::begin(kAirMissiles), std::end(kAirMissiles), id) ||
        isListed(std::begin(kAntiShipMissiles), std::end(kAntiShipMissiles), id))
        return (u32)WeaponGroup::AntiShip;
    return 0;
}
namespace at {
constexpr u32 rackAmmunition = 1016, rackHang = 72, hangNext = 68, rackReserve = 1156;   // Gun +3F8h; BombRack +48h, item +44h, +484h (wpn.cpp Legacy32_Device)
constexpr u32 deviceName = 84, deviceRepeatTime = 224;                                        // DeviceClass +54h Name, +E0h RepeatTime (asm GroupOf)
}  // namespace at
constexpr u32 kRackTables[] = {game::exe::vtable::BombRack, game::exe::vtable::MultipleBombRack};
constexpr int kMostPlaneTypes = 8, kMostRackParts = 200, kMostHanging = 64;   // the asm's limits (ENUM)
struct PlaneType {
    u32 cls = 0;        // DeviceClass of the racks (the selection word holds it)
    u32 vehicle = 0;    // VehicleClass the rack launches, 0 = none (a bomb)
    s32 id = -1;        // its Lua id
    u32 group = 0;      // 6 / 7, 0 = no missile group
    s32 ammo = 0;       // reserve + hanging, as the asm counts
};
struct PlaneTypes {
    PlaneType type[kMostPlaneTypes];
    int count = 0;
    int find(u32 cls) const { for (int i = 0; i < count; ++i) if (type[i].cls == cls) return i; return -1; }
    bool any(u32 group) const { for (int i = 0; i < count; ++i) if (type[i].group == group) return true; return false; }
    bool anyMissile() const { return any((u32)WeaponGroup::AntiShip) || any((u32)WeaponGroup::Sam); }
};
template <class E> inline bool isRack(E& e, u32 part) { const u32 t = e.r32(part); for (u32 r : kRackTables) if (t == r) return true; return false; }
// the shot a rack releases: its own ammunition (as aam_lock.cpp reads it), else its class's
template <class E> inline u32 rackShotOf(E& e, u32 rack) {
    u32 ammo = e.r32(rack + at::rackAmmunition);
    if (!ammo) { const u32 cls = e.r32(rack + at::gunClass); ammo = cls ? e.r32(cls + at::classAmmunition) : 0; }
    return ammo ? e.r32(ammo + at::ammunitionShot) : 0;
}
template <class E> inline PlaneTypes planeTypes(E& e, u32 plane) {
    PlaneTypes out;
    int budget = kMostRackParts;
    for (u32 rack = plane ? e.r32(plane + at::unitFirstGun) : 0; rack && --budget != 0; rack = e.r32(rack + at::gunNext)) {
        if (!isRack(e, rack)) continue;
        const u32 cls = e.r32(rack + at::gunClass);
        if (!cls) continue;
        int i = out.find(cls);
        if (i < 0) {
            if (out.count >= kMostPlaneTypes) continue;
            PlaneType& t = out.type[i = out.count++];
            t.cls = cls;
            const u32 shot = rackShotOf(e, rack);
            const s32 kind = shot ? (s32)e.r32(shot + at::shotKind) : -1;
            const int64_t field = shot ? weapons::missile::vehicleFieldOf(kind) : -1;
            t.vehicle = field < 0 ? 0 : e.r32(shot + (u32)field);
            t.id = t.vehicle ? (s32)e.r32(t.vehicle + at::vehicleClassId) : -1;
            t.group = planeGroupOfClass(t.id, kind == weapons::missile::kMissileShot);
        }
        const s32 reserve = (s32)e.r32(rack + at::rackReserve);
        s32 ammo = reserve > 0 ? reserve : 0;
        int left = kMostHanging;
        for (u32 h = e.r32(rack + at::rackHang); h && left-- > 0; h = e.r32(h + at::hangNext)) ++ammo;
        out.type[i].ammo += ammo;
    }
    return out;
}
// the asm's group of a type (WPNCYCLE6 GroupOf, its word 12550B4h): 1 bombs (RepeatTime below 1 s), 3 a name "AIM-" / "R-33", else 2
template <class E> inline u32 asmCategoryOf(E& e, u32 cls) {
    if (e.rf(cls + at::deviceRepeatTime) < 1.0f) return 1;                 // the asm compares the float's bits with 1.0f's: the same for every RepeatTime
    const u32 name = e.r32(cls + at::deviceName);
    if (!name) return 2;
    const auto startsWith = [&](const char* head) { for (u32 i = 0; i < 4; ++i) if (e.r8(name + i) != (u8)head[i]) return false; return true; };
    return startsWith("AIM-") || startsWith("R-33") ? 3 : 2;
}
// what a key asks of the plane
enum class PlaneKey : u8 { AntiShip, Sam, Cycle, Leave };
// the type that key selects; selected = index of the type selected now (-1 none). -1 = nothing changes.
//   AntiShip / Sam (5 / 6, 3): the next type of that group with ammunition after the selected one (the first when the selection is in another
//     group); none with ammunition: its first type (the asm says EMPTY); the group not carried: -1.
//   Cycle (G): the next type of the selected type's missile group; outside a missile group the first one of group 6, else 7 (a pad has no 5 / 6).
//   Leave (1 / 2): the first type of no missile group with ammunition (bombs, rockets), else of no missile group; none: -1.
inline int planePick(const PlaneTypes& t, int selected, PlaneKey key) {
    const u32 current = selected >= 0 && selected < t.count ? t.type[selected].group : 0;
    u32 group = 0;
    switch (key) {
    case PlaneKey::AntiShip: group = (u32)WeaponGroup::AntiShip; break;
    case PlaneKey::Sam: group = (u32)WeaponGroup::Sam; break;
    case PlaneKey::Cycle: group = current ? current : t.any((u32)WeaponGroup::AntiShip) ? (u32)WeaponGroup::AntiShip : (u32)WeaponGroup::Sam; break;
    case PlaneKey::Leave: group = 0; break;
    }
    int firstOfGroup = -1;
    for (int i = 0; i < t.count; ++i)
        if (t.type[i].group == group) { firstOfGroup = i; break; }
    if (firstOfGroup < 0) return -1;
    if (key == PlaneKey::Leave) {
        for (int i = 0; i < t.count; ++i) if (t.type[i].group == 0 && t.type[i].ammo > 0) return i;
        return firstOfGroup;
    }
    int c = current == group ? selected : -1;                                 // same group: go on after the selected type
    for (int left = t.count; left > 0; --left) {
        if (++c >= t.count) c = 0;
        if (t.type[c].group == group && t.type[c].ammo > 0) return c;
    }
    return firstOfGroup;
}

// e.call through the environment: result in al / eax
template <class E> inline u32 callAl(E& e, u32 fn, u32 self, std::initializer_list<u32> a) { return e.call(fn, self, a.begin(), (int)a.size(), 1).eax & 0xFF; }
template <class E> inline void callVoid(E& e, u32 fn, u32 self, std::initializer_list<u32> a) { e.call(fn, self, a.begin(), (int)a.size(), 0); }
template <class E> inline bool isKindOf(E& e, u32 object, u32 kind) { return callAl(e, e.r32(e.r32(object) + at::slotIsKindOf), object, {kind}) != 0; }
// the parts list of a unit (+48h, next +44h) holds more than guns (radars, ...): only a gun has a GunClass at +3F4h (Lenovo 16/12: crash in
// nextType reading 38FD86B4 through a non-gun part). Every walk over the parts asks this first, as 9542B0 does.
template <class E> inline bool isGun(E& e, u32 part) { return part != 0 && isKindOf(e, part, at::kindGun); }
// a squadron answers to the kinds 24, 2, 1, 0 only (007EFB00): it is no unit (5) and no plane (15), its planes are. An order on aircraft (T, right click)
// is on the squadron, a missile in flight is a squadron of one: what it is, its first plane says. No plane left: the squadron itself.
template <class E> inline u32 firstPlaneOf(E& e, u32 target) {
    if (!target || !isKindOf(e, target, at::kindSquadron)) return target;
    const u32 leader = e.r32(target + at::squadronLeader);
    return leader ? leader : target;
}
template <class E> inline SamTarget samTarget(E& e, u32 target) {
    target = firstPlaneOf(e, target);
    if (!target || !isKindOf(e, target, at::kindUnit)) return SamTarget::No;
    if (isKindOf(e, target, at::kindKamikaze)) {
        const u32 cls = e.r32(target + at::unitClass);
        const s32 id = cls ? (s32)e.r32(cls + at::vehicleClassId) : -1;
        return isOtherMissile(id) ? SamTarget::No : SamTarget::Missile;
    }
    return isKindOf(e, target, at::kindPlane) ? SamTarget::Plane : SamTarget::No;
}
template <class E> inline u32 localSlot(E& e) { return e.r32(e.r32(calls::gameSession) + at::sessionLocalSlot); }

// ---- 009542B0 Unit_HasWeaponGroup: may this unit's player use the group (roles free or his, depth, one gun of the kind)
template <class E> inline bool ownerAllows(E& e, u32 unit, const GroupRow& r) {
    const u32 owner = e.r32(unit + r.ownerField);
    if (owner == at::nobody) return true;
    const u32 slot = localSlot(e);
    if (owner == slot) return true;
    return r.openRole != 0 && callAl(e, calls::roleOpenToSlot, unit, {r.openRole, slot}) != 0;
}
// ---- parts of the mod that are guns only in form (GUNDOTS 23.12). A part a script swings (the torpedo tube doors of SUBDOORS 29.11, the missile
// hatches of the Typhoon) must be a Single_Turning_Gun, the only thing GunForceFireWithAngle (4th argument: turn only) can turn; the static decorations
// of the Iowa 1984 (Mk 143 / Mk 141 launchers) are the same copies of device 698. They kept 698's Function LIGHTARTILLERY, so the game took each for
// a gun of the artillery group: one sight icon per door (owner photo 23.12: the Type B I-111 showed 1 + 6 icons for its one 14 cm gun, the Gato
// 1 + 10), the player's crosshair turned them and fire pulled their trigger. They are known by the DeviceClass Name (+54h): the names below are
// the ones the data gives them. tools/checks/hud_group_dots.py keeps every device of the data that fires the script's harmless bullet in this list
// or in its list of script weapons (696 Cruise missiles, 697 Decoys: a click of their group fires them, so they stay in it).
constexpr const char* kScriptParts[] = {"Torpedo door", "Missile hatch", "Mk 143 ABL (Tomahawk)", "Mk 141 Harpoon"};
template <class E> inline bool textIs(E& e, u32 text, const char* want) {
    for (u32 i = 0;; ++i) {
        const u8 c = e.r8(text + i);
        if (c != (u8)want[i]) return false;
        if (c == 0) return true;
    }
}
template <class E> inline bool isScriptPart(E& e, u32 gun) {
    const u32 cls = e.r32(gun + at::gunClass);
    const u32 name = cls ? e.r32(cls + at::deviceName) : 0;
    if (!name) return false;
    for (const char* part : kScriptParts) if (textIs(e, name, part)) return true;
    return false;
}
// a CIWS ([aa] ciws=1): its own fire control alone turns and fires it (aa/ciws_rules.h, gunners.h ciwsStep). Its device Function is AAMACHINEGUN, so
// the exe's rule 954210 took it for the player's AA group and every aim message turned it with the mouse. Told by the name of its bullet class, as gunners.h
constexpr u32 shotClassName = 20, bulletFirst = 1, bulletLast = 3;                                     // ShotClass +14h name; shot kinds of a bullet (gun.h)
template <class E> inline bool isAutomaticGun(E& e, u32 gun) {
    if (!aafire::settings().ciws) return false;
    const u32 cls = e.r32(gun + at::gunClass), ammo = cls ? e.r32(cls + at::classAmmunition) : 0, shot = ammo ? e.r32(ammo + at::ammunitionShot) : 0;
    const u32 kind = shot ? e.r32(shot + at::shotKind) : 0, from = kind >= bulletFirst && kind <= bulletLast ? e.r32(shot + shotClassName) : 0;
    if (!from) return false;
    char name[64] = {};
    for (u32 i = 0; i + 1 < sizeof name && (name[i] = (char)e.r8(from + i)) != 0;) ++i;
    return aafire::isCiwsName(name);
}
// no gun of the stock groups 2..5 whatever its Function says: a missile launcher (its group is 6 / 7), a part of the list above or a CIWS
template <class E> inline bool leavesStockGroups(E& e, u32 gun) { return missileGroupOf(e, gun) != 0 || isScriptPart(e, gun) || isAutomaticGun(e, gun); }

template <class E> inline bool gunMatches(E& e, u32 gun, const GroupRow& row) {
    switch (row.gunTest) {
    // the exe's own test first (954337 / 9543B4 / 954425), then ours: a gun of a missile group (5/6) or a script part is not in the old groups
    case GunTest::AntiAir: return callAl(e, calls::isAntiAir, gun, {}) != 0 && !leavesStockGroups(e, gun);
    case GunTest::Artillery: return callAl(e, calls::isArtillery, gun, {}) != 0 && !leavesStockGroups(e, gun);
    case GunTest::Function7: return e.r32(e.r32(gun + at::gunClass) + at::classFunction) == 7 && !leavesStockGroups(e, gun);
    case GunTest::Function8or9: { const u32 f = e.r32(e.r32(gun + at::gunClass) + at::classFunction); return f == 8 || f == 9; }
    case GunTest::Missile: return missileGroupOf(e, gun) == (u32)row.group;
    default: return false;
    }
}
template <class E> inline bool deeperThan3m(E& e, u32 unit) {
    if (e.r8(unit + at::unitPoseFresh) == 0) callVoid(e, calls::refreshPose, unit, {});
    return -3.0f > e.rf(unit + at::unitHeight);
}
template <class E> inline bool hasGroup(E& e, u32 unit, u32 group) {
    if (group >= (u32)kWeaponGroupCount) return false;
    const GroupRow& r = kGroups[group];
    if (r.unitRule != UnitRule::Guns) return r.unitRule == UnitRule::Always;
    if (r.ownerField && !ownerAllows(e, unit, r)) return false;
    if (r.depth == Depth::NotDeep && isKindOf(e, unit, at::kindSubmarine) && deeperThan3m(e, unit)) return false;
    if (r.depth == Depth::Shallow && isKindOf(e, unit, at::kindSubmarine) && callAl(e, calls::shallowEnoughToEngage, unit, {}) == 0) return false;
    for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext))
        if (isKindOf(e, gun, at::kindGun) && gunMatches(e, gun, r)) return true;
    return false;
}

// ---- the group screen (HudWeaponGroupScreen): its units, the chosen group
template <class E> inline u32 unitAt(E& e, u32 screen, s32 i) { return e.r32(e.r32(screen + at::screenUnits) + (u32)i * at::entrySize + at::entryUnit); }

// 00545B30: one unit of the screen has the group (asked through the game's function: whichever version of it runs)
template <class E> inline bool anyUnitHasGroup(E& e, u32 screen, s32 group) {
    for (s32 i = 0; i < (s32)e.r32(screen + at::screenUnitCount); ++i) {
        const u32 unit = unitAt(e, screen, i);
        if (unit != 0 && callAl(e, calls::hasWeaponGroup, unit, {(u32)group}) != 0) return true;
    }
    return false;
}

// the screen functions below ask 545B30 through the game's address, as the machine code does: whichever version is installed answers
template <class E> inline bool screenHasGroup(E& e, u32 screen, s32 group) {
    return callAl(e, calls::anyUnitHasGroup, screen, {(u32)group}) != 0;
}

template <class E> inline void switchTo(E& e, u32 screen, s32 group) {
    callVoid(e, calls::setAllGroupRoles, screen, {0});
    e.w32(screen + at::screenGroup, (u32)group);
    callVoid(e, calls::setAllGroupRoles, screen, {1});
    callVoid(e, calls::showAaHint, screen, {});
}

// 00548410 StepGroup(forward): the next group (forward) or the one before that a unit has; none -> 0. Group 0 is never stepped to.
// The step (IC_GUNC_CHANGE, a lost group) stays in the family of the current group (owner, B10.47: torpedoes, AA and guns came round in the
// missile cycle; they have keys 1..4, the missiles 5 / 6): from a stock group (0..5) through 1..5 only, as the game's own mod-6 ring; from a
// missile group through 6 / 7 only. Only when the family has no group left (the last launcher lost) does it go to any group the units have.
constexpr bool sameFamily(s32 a, s32 b) { return isMissileGroup((u32)a) == isMissileGroup((u32)b); }
template <class E> inline void stepGroup(E& e, u32 screen, u32 forward) {
    if (unitAt(e, screen, 0) == 0) return;
    const s32 current = (s32)e.r32(screen + at::screenGroup);
    bool there[kWeaponGroupCount] = {};
    bool any = false, anyInFamily = false;
    for (s32 g = 1; g < kWeaponGroupCount; ++g) {
        any |= there[g] = screenHasGroup(e, screen, g);
        anyInFamily |= there[g] && sameFamily(g, current);
    }
    if (anyInFamily)
        for (s32 g = 1; g < kWeaponGroupCount; ++g) there[g] = there[g] && sameFamily(g, current);
    s32 next = 0;
    if (any) {
        const s32 step = (u8)forward == 0 ? kWeaponGroupCount - 1 : 1;
        next = current;
        do next = (next + step) % kWeaponGroupCount; while (!there[next]);
    }
    if (next != (s32)e.r32(screen + at::screenGroup)) switchTo(e, screen, next);
}

// 005484B0 SelectGroup(group): take it when it is not the current one and a unit has it
template <class E> inline void selectGroup(E& e, u32 screen, s32 group) {
    if ((s32)e.r32(screen + at::screenGroup) == group) return;
    if (!screenHasGroup(e, screen, group)) return;
    switchTo(e, screen, group);
}

// 00545410 SetUnitGroupRoles(unit, on): take (on = 1) or give back the roles of the current group on one unit
template <class E> inline void setUnitGroupRoles(E& e, u32 screen, u32 unit, u32 on) {
    const s32 group = (s32)e.r32(screen + at::screenGroup);
    if (!callAl(e, calls::hasWeaponGroup, unit, {(u32)group}) && on == 1) return;
    const GroupRow* r = rowOf(group);
    if (r && r->roleBits) callVoid(e, calls::sendRoleTransfer, unit, {r->roleBits, on});
}

// 00548300 UpdateGroupSight
template <class E> inline void updateSight(E& e, u32 screen) {
    if (e.r32(screen + at::screenActive) == 0) return;
    const GroupRow* r = rowOf((s32)e.r32(screen + at::screenGroup));
    if (!r || r->sight == kSightNone) return;
    if (r->sight == kSightClear) callVoid(e, calls::clearSights, screen, {});
    else callVoid(e, calls::layoutSights, screen, {(u32)r->sight});
}

// 00545370 (unit) / 00545E50 (any unit of the screen, through 00545B80): does the player hold a role of the group
template <class E> inline bool holdsOnUnit(E& e, u32 unit, s32 group) {
    const GroupRow* r = rowOf(group);
    if (!r) return false;
    if (!r->serveRoles) return true;
    for (u32 role = 0; role < 32; ++role)
        if ((r->serveRoles >> role & 1) && callAl(e, calls::isMine, unit, {role})) return true;
    return false;
}
template <class E> inline bool holdsOnScreen(E& e, u32 screen) {
    const GroupRow* r = rowOf((s32)e.r32(screen + at::screenGroup));
    if (!r) return false;
    if (!r->serveRoles) return true;
    for (u32 role = 0; role < 32; ++role)
        if (r->serveRoles >> role & 1)
            for (s32 i = 0; i < (s32)e.r32(screen + at::screenUnitCount); ++i)
                if (const u32 unit = unitAt(e, screen, i); unit && callAl(e, calls::isMine, unit, {role})) return true;
    return false;
}

// ---- the missile type chosen in groups 6 / 7, per unit (a side table: the Unit struct has no room, and the network no bit: local only)
inline std::map<u32, s32>& chosenTypes(u32 group) {
    static std::map<u32, s32> table[2];
    static u32 known = 0;                                                                  // a ship of the next mission may lie where this one lay
    if (const u32 ended = ::mission_end::worldsEnded.load(); known != ended) { known = ended; table[0].clear(); table[1].clear(); }
    return table[group == (u32)WeaponGroup::Sam ? 1 : 0];
}
// the types of a unit in the order of its guns: next after `after` (-1 = the first); -1 = the unit has none
template <class E> inline s32 nextType(E& e, u32 unit, u32 group, s32 after) {
    s32 first = -1;
    bool passed = after < 0;
    for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext)) {
        if (!isGun(e, gun) || missileGroupOf(e, gun) != group) continue;
        const s32 id = missileClassOf(e, gun);
        if (first < 0) first = id;
        if (passed && id != after) return id;
        if (id == after) passed = true;
    }
    return first;
}
// the chosen type; the first one when none was chosen or the unit lost it
template <class E> inline s32 chosenType(E& e, u32 unit, u32 group) {
    auto& table = chosenTypes(group);
    const auto it = table.find(unit);
    if (it != table.end()) {
        for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext))
            if (isGun(e, gun) && missileGroupOf(e, gun) == group && missileClassOf(e, gun) == it->second) return it->second;
    }
    const s32 first = nextType(e, unit, group, -1);
    if (first < 0) table.erase(unit); else table[unit] = first;
    return first;
}
// same key again or G: the next type of the first unit; every unit of the screen that has it takes it too
template <class E> inline void cycleType(E& e, u32 screen, u32 group) {
    const u32 lead = unitAt(e, screen, 0);
    if (!lead) return;
    const s32 next = nextType(e, lead, group, chosenType(e, lead, group));
    if (next < 0) return;
    for (s32 i = 0; i < (s32)e.r32(screen + at::screenUnitCount); ++i) {
        const u32 unit = unitAt(e, screen, i);
        if (!unit) continue;
        for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext))
            if (isGun(e, gun) && missileClassOf(e, gun) == next) { chosenTypes(group)[unit] = next; break; }
    }
}
// 954210 before its own rule: 0 = a missile launcher never answers a stock group's aim message (it is in group 6 / 7), nor does a script part (its
// script alone turns it: the player's crosshair shut the doors the torpedo script had opened), nor a CIWS (isAutomaticGun), -1 = the game's rule
template <class E> inline int missileAccepts(E& e, u32 gun) {
    if (!isGun(e, gun)) return -1;                                                         // 959C20 asks only guns; keep it so
    return leavesStockGroups(e, gun) ? 0 : -1;
}
// the player's target of a unit (key T or right click: the attack order -> WeaponDirector fireTarget), 0 = none or dead. The ship's automatic
// search fills the same fireTarget: only isPlayersChoice (director/state/settings.h TargetRule::isPrimary) tells his order from it. Without that
// test a failed T press fired the Harpoon at what the ship had picked (owner's flight 25.12: nine presses found nothing, the shot went to unit 21).
// As UnitGetAttackTarget (script/orders.cpp): director = unit vcall +114h, hasTarget = director vcall +48h (2), fireTarget = vcall +2Ch.
namespace at {
constexpr u32 slotDirector = 0x114, slotHasTarget = 0x48, slotFireTarget = 0x2C, unitIsDead = 0x5D, unitSide = offsetof(exe_fields::Entity, side);
constexpr u32 messageGroup = 0x1C, messageFirePressed = 0x35, viewUnitPick = 0xCC, pickUnderCrosshair = 0x4C;   // gun-aim message 79h (ctor 954A10, built by 5484F0): +34h fire held, +35h fire pressed this frame
constexpr u32 sessionMode = 0x1FE4, kGuest = 2;                 // Game: in a game of several players a guest only hears of the host's shots
}  // namespace at
template <class E> inline u32 playerTarget(E& e, u32 unit) {
    const u32 director = e.call(e.r32(e.r32(unit) + at::slotDirector), unit, nullptr, 0, 1).eax;
    if (!director || !callAl(e, e.r32(e.r32(director) + at::slotHasTarget), director, {2})) return 0;
    if (!e.isPlayersChoice(director)) return 0;
    const u32 target = e.call(e.r32(e.r32(director) + at::slotFireTarget), director, nullptr, 0, 1).eax;
    return target && e.r8(target + at::unitIsDead) == 0 ? target : 0;
}
// the launcher of the chosen type that fires the player's next missile: the first one in the unit's list that works and has a cell / tube
// loaded now (Gun_IsOperational, Gun_CanFire(now) 729A80: reload, pauses). Not the turret's fire sectors: the missile leaves by its launcher
// kind (missiles/launch_style.h), not along the launcher's aim. 0 = none ready.
template <class E> inline u32 readyLauncher(E& e, u32 unit, s32 type) {
    for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext))
        if (isGun(e, gun) && missileClassOf(e, gun) == type && callAl(e, game::exe::fn::gun::isOperational, gun, {}) &&
            callAl(e, game::exe::fn::gun::baseCanFire, gun, {1}))
            return gun;
    return 0;
}
// the unit under the crosshair this frame: what the game's own pick (HudUnitPickScreen_PickUnit 526A40: the ray, else the unit nearest the
// screen centre; planes and squadron members too) left in the pick screen (view +CCh) at +4Ch. target_pick.h (key X) reads the same.
template <class E> inline u32 unitUnderCrosshair(E& e) {
    const u32 view = e.r32(owners::viewPlace()), pick = view ? e.r32(view + at::viewUnitPick) : 0;
    return pick ? e.r32(pick + at::pickUnderCrosshair) : 0;
}
// what a unit is to a missile (missiles/target_rule.h)
template <class E> inline weapons::missile::rule::Thing thingOf(E& e, u32 target) {
    namespace rule = weapons::missile::rule;
    target = firstPlaneOf(e, target);
    if (!target || !isKindOf(e, target, at::kindUnit)) return rule::Thing::None;   // a squadron without a plane too
    rule::Kinds k{};
    k.plane = isKindOf(e, target, at::kindPlane), k.kamikaze = isKindOf(e, target, at::kindKamikaze);
    k.ship = isKindOf(e, target, at::kindShip), k.submarine = k.ship && isKindOf(e, target, at::kindSubmarine);
    if (k.kamikaze) if (const u32 cls = e.r32(target + at::unitClass)) k.vehicle = (s32)e.r32(cls + at::vehicleClassId);
    if (k.submarine) k.height = e.rf(target + at::unitHeight);
    return rule::thingOf(k);
}
// the target of the player's missile of class `type`, in this order (owner 25.12):
//   1. the target he chose (T / right click), while it lives. A kind this missile cannot hit: refused and he is told why, never swapped - only a
//      SAM still takes the aircraft or missile he points at (B10.49 Lenovo: the key gave no order on aircraft).
//   2. none chosen, or it is gone: the enemy under the crosshair, if this missile hits it.
//   3. nothing there: an anti-ship missile is not fired (NoTarget); a SAM takes the ship's own pick, {0, None}: aircraft and missiles only.
// In flight nothing changes the target: when it is gone a Harpoon takes no other ship but climbs and bursts (shared/msl_policy.h); only the
// datalink missiles (Tomahawk, AGM-109) are given the nearest one ahead.
struct PlayersAim { u32 target; weapons::missile::rule::Refusal refused; };
template <class E> inline PlayersAim playersAim(E& e, u32 unit, s32 type) {
    namespace rule = weapons::missile::rule;
    const u32 ordered = playerTarget(e, unit);
    if (ordered && rule::accepts(type, thingOf(e, ordered))) return {ordered, rule::Refusal::None};
    if (!ordered || rule::isSam(type)) {
        const u32 aimed = unitUnderCrosshair(e);
        const bool isEnemy = aimed && aimed != unit && e.r8(aimed + at::unitIsDead) == 0 && e.r32(aimed + at::unitSide) != e.r32(unit + at::unitSide);
        if (isEnemy && rule::accepts(type, thingOf(e, aimed))) return {aimed, rule::Refusal::None};
        if (!ordered && !rule::isSam(type)) return {0, isEnemy ? rule::wrongKind(type) : rule::Refusal::NoTarget};
    }
    return {0, ordered ? rule::wrongKind(type) : rule::Refusal::None};
}
// 959C20 for groups 6 / 7 (owner, B10.47: "SAM: fire does nothing"; "Tomahawk: only the ship's own salvos"). The aim message of a missile
// group no longer runs the game's rules for groups 2, 3, 4: their trigger needs a ballistic or a gun solution (the artillery rule a gravity
// arc at the shot's V0 - the Tomahawk's 45 m/s reaches 206 m -, the AA rule the turret within 3 degrees of the lead), which a guided missile
// does not have. Here: each press of fire launches one missile of the chosen type from a ready launcher, at missileTarget. The launch tells
// createShot (gun_fire.h) that it is the player's (missiles/player_shot.h): that target, and "OUT OF RANGE" when missile_reach.h says it
// cannot get there (the shot still flies). While the group is chosen the crews fire no missile of the ship (MissilesSelected, owner 25.12), so a
// loaded cell waits for his press. A press that finds none is remembered for kPressKept and the first cell loaded in that time is his - this
// function runs with every aim message (every frame of the group screen); the HUD line counts the seconds (missileLine). Returns the launcher fired, 0 = none.
struct Fired { u32 target = 0; weapons::missile::rule::Refusal refused = weapons::missile::rule::Refusal::None; };   // for the log
template <class E> inline u32 fireMissile(E& e, u32 unit, u32 message, u32 group, Fired* said = nullptr) {
    namespace msl = weapons::missile;
    if (!isMissileGroup(group)) return 0;
    if (e.r32(e.r32(calls::gameSession) + at::sessionMode) == at::kGuest) return 0;
    const float now = e.rf(game::exe::var::gameTime);
    const s32 type = chosenType(e, unit, group);
    const bool pressed = e.r8(message + at::messageFirePressed) != 0;
    const bool waiting = msl::isHeld(unit, type, now);
    if (msl::playerHold().unit.load() == unit && !waiting) msl::releaseHold();   // ran out, or another type chosen
    if (type < 0 || (!pressed && !waiting)) return 0;
    if (pressed && !msl::rule::isSam(type)) msl::noteFiredByHand(unit, now);
    const PlayersAim aim = playersAim(e, unit, type);
    if (said) *said = {aim.target, aim.refused};
    if (aim.refused != msl::rule::Refusal::None) { msl::rule::tellPlayer(aim.refused); msl::releaseHold(); return 0; }
    const u32 gun = readyLauncher(e, unit, type);
    if (!gun) {
        if (pressed) msl::holdForPlayer(unit, type, now + msl::kPressKept);
        return 0;
    }
    msl::PlayerShot& order = msl::playerShot();
    order = {gun, aim.target, msl::rule::Refusal::None};
    // Gun vcall +1D8h Gun_Fire(isGiven, turn, out) 730160: one shot now, no aim or reload test; isGiven 0: the launcher's own scatter
    callVoid(e, e.r32(e.r32(gun) + game::exe::slot::gun::fire), gun, {0, 0, 0});
    const msl::rule::Refusal refused = order.refused;                         // set by gun_fire.h fire: it did not fire
    order = {};
    msl::releaseHold();
    msl::rule::tellPlayer(refused);
    if (said) said->refused = refused;
    return refused == msl::rule::Refusal::None ? gun : 0;
}
// the player left the missile groups (a stock group's aim message): nothing stays held for him
template <class E> inline void leaveMissileGroups(E&, u32 unit) {
    if (weapons::missile::playerHold().unit.load() == unit) weapons::missile::releaseHold();
}
// how soon the next missile of the type can go: 0 = now, > 0 = seconds of loading left, kNoneLeft = every launcher is empty, kBroken = none works
namespace at { constexpr u32 gunReloadLeft = 0x414, gunBarrelCount = 0x448, gunBarrelPause = 0x450; }   // Gun (game_types.h)
constexpr float kNoneLeft = -1.0f, kBroken = -2.0f, kNeverLoaded = 1e30f;  // a barrel without ammunition: reloadLeft = FLT_MAX
template <class E> inline float secondsToReady(E& e, u32 unit, s32 type) {
    if (readyLauncher(e, unit, type)) return 0.0f;
    bool works = false;
    float least = kNeverLoaded;
    for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext)) {
        if (!isGun(e, gun) || missileClassOf(e, gun) != type || !callAl(e, game::exe::fn::gun::isOperational, gun, {})) continue;
        works = true;
        const u32 left = e.r32(gun + at::gunReloadLeft);
        const float pause = e.rf(gun + at::gunBarrelPause);
        for (s32 b = 0; left && b < (s32)e.r32(gun + at::gunBarrelCount); ++b) {
            const float one = e.rf(left + 4 * (u32)b);
            if (one < kNeverLoaded) least = std::min(least, std::max(one, pause));
        }
    }
    return !works ? kBroken : least >= kNeverLoaded ? kNoneLeft : std::max(least, 0.1f);   // loaded but still held back a moment: not "now"
}
// how many missiles of the type the ship still has, kNoNumber where the game keeps none. Only a launcher with the Function TORPEDO (Harpoon 676, P-1000 686)
// takes its rounds from a stock, the ship's torpedoes (Ship_HasAmmunition 810D80, Ship_UseAmmunition 810DA0; class MaxTorpedoStock, -1 = without end),
// so its torpedo tubes draw on the same number; every other launcher (Ammo 9999: SAMs, Tomahawk, P-700, YJ-18) is refilled for ever.
// Counted as the game counts torpedoes (815850): what is in the working launchers, loading ones too (their round is taken already), and the stock.
namespace at { constexpr u32 spareTorpedoes = offsetof(exe_fields::Ship, spareTorpedoes); constexpr s32 functionTorpedo = 7; }
constexpr s32 kNoNumber = -1;
template <class E> inline s32 missilesLeft(E& e, u32 unit, s32 type) {
    if (!unit || !isKindOf(e, unit, at::kindShip)) return kNoNumber;
    const s32 spare = (s32)e.r32(unit + at::spareTorpedoes);
    if (spare < 0) return kNoNumber;
    s32 left = spare;
    bool fromStock = false;
    for (u32 gun = e.r32(unit + at::unitFirstGun); gun != 0; gun = e.r32(gun + at::gunNext)) {
        if (!isGun(e, gun) || missileClassOf(e, gun) != type || !callAl(e, game::exe::fn::gun::isOperational, gun, {})) continue;
        if ((s32)e.r32(e.r32(gun + at::gunClass) + at::classFunction) != at::functionTorpedo) return kNoNumber;
        fromStock = true;
        const u32 cells = e.r32(gun + at::gunReloadLeft);
        for (s32 b = 0; cells && b < (s32)e.r32(gun + at::gunBarrelCount); ++b) left += e.rf(cells + 4 * (u32)b) < kNeverLoaded ? 1 : 0;
    }
    return fromStock ? left : kNoNumber;
}
// the HUD line of a missile group: "ANTI-SHIP  RGM-84 Harpoon" (the name of the vehicle class); the group name alone when it has none. Nothing to
// fire: why, and for a launcher that loads the seconds left. How many are left, where the game knows it (missilesLeft)
template <class E> inline const char* missileLine(E& e, u32 unit, u32 group) {
    static char line[192];
    const GroupRow* r = rowOf((s32)group);
    if (!r) return nullptr;
    const s32 type = unit ? chosenType(e, unit, group) : -1;
    u32 name = 0;
    for (u32 gun = unit ? e.r32(unit + at::unitFirstGun) : 0; gun != 0 && type >= 0 && !name; gun = e.r32(gun + at::gunNext))
        if (isGun(e, gun) && missileClassOf(e, gun) == type) name = e.r32(missileVehicleOf(e, gun) + at::vehicleClassName);
    std::string missile;
    for (u32 a = name; a && e.r8(a) && missile.size() < 60; ++a) missile += (char)e.r8(a);
    const float wait = type >= 0 ? secondsToReady(e, unit, type) : 0.0f;
    std::string said;                                                      // the group's name and the missile's, each looked up
    if (missile.empty()) said = r->hudText;
    else if (wait == kNoneLeft) said = ::text::playerText("%1  %2  NONE LEFT", {r->hudText, missile});
    else if (wait == kBroken) said = ::text::playerText("%1  %2  LAUNCHER OUT OF ACTION", {r->hudText, missile});
    else if (const s32 left = missilesLeft(e, unit, type); left != kNoNumber)
        said = wait > 0.0f ? ::text::playerText("%1  %2  %4 LEFT  LOADING %3 s", {r->hudText, missile, std::to_string((int)std::ceil(wait)), std::to_string(left)})
                           : ::text::playerText("%1  %2  %3 LEFT", {r->hudText, missile, std::to_string(left)});
    else if (wait > 0.0f) said = ::text::playerText("%1  %2  LOADING %3 s", {r->hudText, missile, std::to_string((int)std::ceil(wait))});
    else said = ::text::playerText("%1  %2", {r->hudText, missile});
    std::snprintf(line, sizeof line, "%s", said.c_str());
    return line;
}
// the HUD line of the screen's group 6 / 7 (weapon_groups.cpp; used by 00648C20); nullptr for the other groups
const char* missileHudText(u32 screen);
// keys 5 / 6 / G (and 3, 1 / 2) on the player's plane: called every frame of the plane's HUD (missiles/aam_lock.cpp) and of the bomber's group
// screen (005484F0). Changes the jet's selected type (planePick); a plane without missiles: nothing. true = a key was taken this frame.
bool planeMissileKeys(u32 plane);
// ours ([scale_fire] shells=1): the HUD line of the artillery group with the kind of shell; nullptr = the game's line
const char* artilleryHudText(u32 screen);
// the same as the text the HUD assigns (00648C20 case 3): our line, else `stock` (the lockit key of the game)
u32 artilleryHudLine(const void* screen, u32 stock);
// 00547A20 (the sight icons of the stock groups 2..5, one per gun of the group): is this gun a missile launcher of group 6 / 7 or a script part? Then it
// is no gun of a stock group whatever its device Function says (Harpoon = TORPEDO, Tomahawk = LIGHTARTILLERY, SM-2 = FLAK, a torpedo door = LIGHTARTILLERY).
// = leavesStockGroups(gun), the test of gunMatches and missileAccepts, so an icon is drawn exactly for the guns Unit_HasWeaponGroup and the aim message
// give to the group. Reads memory only (weapon_groups.cpp).
bool leavesStockGroups(u32 gun);

// 005484F0, the key chain: the first group (in table order) whose key was pressed this frame; -1 = none.
// wasPressed(actionId) is the game's InputAction_WasPressedThisFrame.
template <class F> inline s32 groupForKey(F&& wasPressed) {
    for (const GroupRow& r : kGroups)
        if (r.keyAction && wasPressed(r.keyAction)) return (s32)r.group;
    return -1;
}

// 008BE2F0 GetPlayerActWeapon and 00648C20: the names of a group ("invalid" outside the table, as the game's next string)
inline const char* luaRoleName(s32 group) { const GroupRow* r = rowOf(group); return r ? r->luaRole : "invalid"; }
inline const char* hudTextKey(s32 group) { const GroupRow* r = rowOf(group); return r ? r->hudText : nullptr; }

}  // namespace weapon_groups
