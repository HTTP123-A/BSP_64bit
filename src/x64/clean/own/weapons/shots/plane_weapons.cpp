// plane_weapons.cpp - what planes carry, when they may drop it, and where it would fall.
#include "../own_functions.h"
#include "../../shared/owners.h"
#include "shots_types.h"
#include "own/planes/airframe.h"
#include "own/planes/squadron_record.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::shots {
namespace {
// ---- what hangs below the wings. Kinds of shot classes:
enum OrdnanceKind : s32 {                                                 // ../object_kinds.h
    kBomb = kinds::kBomb, kTorpedo = kinds::kTorpedo, kDepthCharge = kinds::kDepthCharge,
    kDummy = kinds::kDummy,                                               // was "kPilotBomb": 45 is every dummy; the only one planes carry is the piloted bomb (47 is built on it)
    kParatrooper = kinds::kParatrooper, kRocket = kinds::kRocket
};
const game::planes::Attitude& attitudeOf(const Plane* plane) {
    return game::planes::airframeOf(reinterpret_cast<game::planes::Plane*>(const_cast<Plane*>(plane))).attitude;
}
constexpr s32 kRackKind = kinds::kBombRack;
const ShotClass* ordnanceOf(const Gun* rack, u32 which) { return callVirtual<const ShotClass*>(rack, 136, {which}); }                // which: ? loaded now, or ever
bool holds(const Gun* rack, s32 kind) { return callVirtual<bool>(rack, 132, {kind, 0}); }
void* firstOf(const Gun* rack, s32 kind) { return callVirtual<void*>(rack, 134, {kind}); }
bool isKind(const ShotClass* cls, s32 kind) { return callVirtual<bool>(cls, 2, {kind}); }
const ShotClass* classOf(const Gun* rack) { return reinterpret_cast<const ShotClass*>(rack->ammunition->shot.get()); }

bool hasOrdnanceKind(const Plane* plane, s32 kind, u32 which) {
    const auto& bay = game::planes::bayOf(plane);
    for (s32 i = 0; i < bay.count; ++i) {
        const ShotClass* cls = ordnanceOf(bay.rack<Gun>(i), which);
        if (cls && isKind(cls, kind)) return true;
    }
    return false;
}
bool hasReadyRocket(const Plane* plane, u32 which) {
    const auto& bay = game::planes::bayOf(plane);
    for (s32 i = 0; i < bay.count; ++i) {
        const ShotClass* cls = ordnanceOf(bay.rack<Gun>(i), which);
        if (cls && isKind(cls, kRocket) && cls->valueE0 <= 0.0f) return true;
    }
    return false;
}
float leastSwimSpeed(const Plane* plane) {
    const auto& bay = game::planes::bayOf(plane);
    float speed = kNever;
    for (s32 i = 0; i < bay.count; ++i) {
        const ShotClass* cls = classOf(bay.rack<Gun>(i));
        if (cls->kind == kTorpedoShot && !(cls->swimSpeed > speed)) speed = cls->swimSpeed;
    }
    return speed;
}
bool carriesBombs(const Plane* plane, u32 which) {                        // bombs proper, not what else falls
    for (s32 i = 0; i < game::planes::bayOf(plane).count; ++i) {
        const ShotClass* cls = ordnanceOf(game::planes::bayOf(plane).rack<Gun>(i), which);
        if (!cls || !isKind(cls, kBomb)) continue;
        if (!isKind(cls, kDepthCharge) && !isKind(cls, kParatrooper) && !isKind(cls, kTorpedo) && !isKind(cls, kRocket) && !isKind(cls, kDummy)) return true;
    }
    return false;
}
bool carriesDroppedRockets(const Plane* plane, u32 which) {               // rockets that fall before their motor starts
    for (s32 i = 0; i < game::planes::bayOf(plane).count; ++i) {
        const ShotClass* cls = ordnanceOf(game::planes::bayOf(plane).rack<Gun>(i), which);
        if (cls && isKind(cls, kRocket) && !(0.0f >= cls->valueE0)) return true;   // 7B94BF comiss / jb: NaN counts
    }
    return false;
}
void* firstBomb(const Plane* plane) {
    for (s32 i = 0; i < game::planes::bayOf(plane).count; ++i) if (void* bomb = firstOf(game::planes::bayOf(plane).rack<Gun>(i), kBomb)) return bomb;
    return nullptr;
}
float leastTorpedoValue(const Plane* plane) {                             // ? field DC of the torpedo class
    float least = kNever;
    for (s32 i = 0; i < game::planes::bayOf(plane).count; ++i) {
        const ShotClass* cls = classOf(game::planes::bayOf(plane).rack<Gun>(i));
        if (cls->kind == kTorpedoShot) least = std::min(least, cls->acceleration);
    }
    return least;
}
// Height a rocket loses until its motor starts. The game takes seconds squared times g, twice what falling would give; kept, the pilots aim with it.
float dropBeforeIgnition(const ShotClass* rocket) { return rocket->valueE0 * rocket->valueE0 * kGravity; }
float rocketDropOf(const Plane* plane) {
    for (s32 i = 0; i < game::planes::bayOf(plane).count; ++i)
        if (const ShotClass* cls = classOf(game::planes::bayOf(plane).rack<Gun>(i)); cls->kind == kRocketShot) return dropBeforeIgnition(cls);   // as the exe 7BD120: only rocket racks, not Missile ones
    return 0.0f;
}
s32 rocketsLeft(const Plane* plane) {
    s32 rockets = 0;
    forParts(plane, kRackKind, [&](const Gun& rack) { rockets += callVirtual<s32>(&rack, 135, {kRocket}); });
    return rockets;
}
void* rocketToAim(const Plane* plane, u8 startsAtOnce, bool homing) {
    for (Entity* part = plane->firstChild.get(); part; part = part->next.get()) {
        if (!part->isKindOf(kRackKind)) continue;
        const Gun* rack = static_cast<const Gun*>(part);
        if (!holds(rack, kRocket)) continue;
        const ShotClass* cls = ordnanceOf(rack, 0);
        if (!cls || (cls->valueE0 <= 0.0f) != startsAtOnce) continue;
        if (cls->isHoming() == homing || global<u8>(exe::var::anyHoming)) return firstOf(rack, kBomb);
    }
    return nullptr;
}
void reloadRacks(Plane* plane) { forParts(plane, kRackKind, [](const Gun& rack) { callVirtual(&rack, 128); }); }
bool bayHoldsBomb(const Plane* plane) {                                   // the first rack inside the body counts
    const Array<Counted<Mount>>& mounts = plane->cls->mounts;
    for (Entity* part = plane->firstChild.get(); part; part = part->next.get()) {
        if (!part->isKindOf(kRackKind)) continue;
        const Gun* rack = static_cast<const Gun*>(part);
        const Mount* mount = rack->mountIndex >= 0 && rack->mountIndex < mounts.count ? mounts[rack->mountIndex].get() : nullptr;
        if (mount && mount->unknown0D) return holds(rack, kBomb);
    }
    return false;
}

// ---- may it drop now?
bool canRelease(const Plane* plane) {
    const u8* trigger = plane->controls.get() + 0x60;                     // ?
    if (!trigger[0] || *reinterpret_cast<const float*>(trigger + 4) == 1.0f) return true;
    return ::game::planes::insideBay(plane, global<game::u16>(exe::var::pictureParity)) == 0;
}
bool isLevelEnough(const Plane* plane, bool byHand) {
    if (byHand && !canRelease(plane)) return false;
    const float most = *reinterpret_cast<const float*>(call<const u8*>(exe::fn::settings::tuning, 0) + 0x550);
    return std::fabs(attitudeOf(plane).roll) <= most && std::fabs(attitudeOf(plane).pitch) <= most;
}
bool bombClearsPlane(const Plane* plane) {                                // the steeper it climbs or dives, the less it may lean over
    constexpr float kSteepDive = -0.87266463f, kMostTogether = 1.39626348f;                                                          // 50 and 80 degrees
    if (const auto* bomb = static_cast<const Entity*>(firstBomb(plane)); bomb && bomb->isKindOf(kRocket)) {
        const auto* flight = reinterpret_cast<const Flight*>(reinterpret_cast<const u8*>(bomb) + 0x310);
        if (flight->cls->valueE0 <= 0.0f) return true;                    // a rocket that starts at once
    }
    if (attitudeOf(plane).pitch <= kSteepDive) return true;
    return std::fabs(attitudeOf(plane).roll) <= std::max(kMostTogether - std::fabs(attitudeOf(plane).pitch), 0.0f);
}

// ---- where does it fall?
float secondsToFall(const Plane* plane, float height) {
    if (height <= 0.0f) return 0.0f;
    const float down = plane->velocity().y - global<float>(exe::var::releaseSpeed);
    return (std::sqrt(2.0f * height * kGravity + down * down) + down) / kGravity;
}
// For the bomb sight. The height of the ground below the impact is not known before the impact is, so it is found in some steps,
// and the result follows slowly: over hills the mark would jump otherwise.
Vec3* bombImpact(Plane* plane, Vec3* out) {
    constexpr int kTries = 11;
    constexpr float kGoodEnough = 5.0f, kOneStep = 0.05f;
    const Vec3 from = positionOf(plane), velocity = plane->velocity();
    const float highest = std::max(from.y - kGoodEnough, 0.0f);
    float ground = 0.0f;
    for (int i = 0; i < kTries; ++i) {
        const float seconds = secondsToFall(plane, from.y - ground) + kOneStep;
        *out = {from.x + velocity.x * seconds, ground, from.z + velocity.z * seconds};
        const float found = std::min(std::max(callFloat(exe::fn::plane::groundHeight, owners::game<u32>(), {out->x, out->z}), 0.0f), highest);
        if (std::fabs(found - ground) < kGoodEnough) break;
        ground = found;
    }
    const float now = gameTime();
    const float before = ramp(0.0f, 0.8f, 0.5f, 0.0f, now - plane->impactSeconds);                                                   // how much the last forecast still counts
    if (before > 0.0f) out->y = ramp(0.0f, out->y, 1.0f, plane->impactHeight, before);
    plane->impactHeight = out->y;
    plane->impactSeconds = now;
    return out;
}
s32 rocketDistanceIndex(const Entity* target) {                           // from how far away planes fire rockets: column of a settings table
    enum { kShip = 6, kMotherShip = 9, kCruiser = 10, kCargo = 11, kBattleship = 13 };
    if (!target || !target->isKindOf(kShip)) return 2;
    if (target->isKindOf(kMotherShip) || target->isKindOf(kBattleship)) return 0;
    return target->isKindOf(kCargo) || target->isKindOf(kCruiser) ? 1 : 2;
}

// ---- the list of planes that fire their guns in this moment
struct FiringPlanes { u32 table; Ref<game::Lock> lock; };
game::Lock* lockOfList() { return call<FiringPlanes*>(exe::fn::plane::firingPlanes, 0)->lock.get(); }
Array<Ref<Plane>>& firingPlanes() { return global<Array<Ref<Plane>>>(exe::var::firingPlaneList); }
void startFiring(Plane* plane) {
    const game::Guard guard(lockOfList());
    plane->isListedAsFiring = 1;
    Array<Ref<Plane>>& planes = firingPlanes();
    if (planes.count == planes.capacity) planes.reserve(planes.capacity * 2 + 2);   // as 7C74A0: this list grows to 2n + 2, not 2n
    planes.append({addressOf(plane)});
}
void endFiring(Plane* plane) {
    const game::Guard guard(lockOfList());
    plane->isListedAsFiring = 0;
    Array<Ref<Plane>>& planes = firingPlanes();
    for (s32 i = 0; i < planes.count; ++i) if (planes[i].get() == plane) { planes.removeUnordered(i); return; }
}
struct Wander { u8 unknown00[0x2C]; float direction; };
void shakeCockpit(const Plane* plane, u8* camera) {
    const float strength = *reinterpret_cast<const float*>(call<const u8*>(exe::fn::settings::tuning, 0) + 0x94);
    *reinterpret_cast<float*>(camera + 0x3AC) = -(plane->shake * strength);
    auto* wander = reinterpret_cast<Wander*>(camera + 0x428);
    const float direction = plane->isFiring && plane->isCommitted ? 1.0f : -1.0f;
    if (direction > 0.0f && wander->direction <= 0.0f) call(exe::fn::randomWander::retarget, wander);
    wander->direction = direction;
}

// ---- the same questions to a whole squadron
const game::planes::Roster& members(const PlaneSquadron* squadron) {
    return game::planes::rosterOf(reinterpret_cast<const game::planes::Squadron*>(squadron));
}
Plane* member(const PlaneSquadron* squadron, s32 index) {
    return reinterpret_cast<Plane*>(members(squadron).items[index]);
}
template <u32 QUESTION> bool anyPlane(const PlaneSquadron* squadron, u32 which) {
    for (s32 i = 0; i < members(squadron).count; ++i) if (call<bool>(QUESTION, member(squadron, i), {which})) return true;
    return false;
}
s32 squadronAmmunition(const PlaneSquadron* squadron) {                   // the number the HUD and the mission scripts use
    static constexpr std::pair<u32, s32> kOrder[] = {{exe::fn::armedPlane::carriesTorpedo, 2}, {exe::fn::armedPlane::carriesDepthCharge, 3}, {exe::fn::armedPlane::carriesRocket, 4},
                                                     {exe::fn::armedPlane::carriesMen, 5}, {exe::fn::armedPlane::carriesPilotedBomb, 6}, {exe::fn::armedPlane::carriesBombs, 1}};
    for (s32 i = 0; i < members(squadron).count; ++i) {
        Plane* const plane = member(squadron, i);                         // one plane for all six questions: its place stays filled in the exe's list
        for (const auto& [question, number] : kOrder) if (call<bool>(question, plane, {1})) return number;
    }
    return 0;
}
void reloadSquadron(PlaneSquadron* squadron) {
    for (s32 i = 0; i < members(squadron).count; ++i) reloadRacks(member(squadron, i));
    squadron->racksAreFull = 1;
}
bool leaderWaitsForKamikaze(const PlaneSquadron* squadron) {
    constexpr s32 kKamikaze = 23;
    const Plane* leader = member(squadron, 0);
    return leader && leader->isKindOf(kKamikaze) && !leader->isCommitted;
}

extern "C" const x32::Fn k3a_007B3C00 = GAME_MEMBER(rocketDistanceIndex); extern "C" void k3_007B3C00(x32::Cpu& c) { k3a_007B3C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B9320 = GAME_MEMBER(carriesBombs); extern "C" void k3_007B9320(x32::Cpu& c) { k3a_007B9320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B9510 = GAME_MEMBER(firstBomb); extern "C" void k3_007B9510(x32::Cpu& c) { k3a_007B9510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BC7A0 = GAME_MEMBER(bombClearsPlane); extern "C" void k3_007BC7A0(x32::Cpu& c) { k3a_007BC7A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BCC80 = GAME_MEMBER(secondsToFall); extern "C" void k3_007BCC80(x32::Cpu& c) { k3a_007BCC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1D80 = GAME_MEMBER(reloadRacks); extern "C" void k3_007C1D80(x32::Cpu& c) { k3a_007C1D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1DE0 = GAME_MEMBER(rocketsLeft); extern "C" void k3_007C1DE0(x32::Cpu& c) { k3a_007C1DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C1EB0 = GAME_MEMBER(rocketToAim); extern "C" void k3_007C1EB0(x32::Cpu& c) { k3a_007C1EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C21D0 = GAME_MEMBER(bombImpact); extern "C" void k3_007C21D0(x32::Cpu& c) { k3a_007C21D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C7750 = GAME_MEMBER(isLevelEnough); extern "C" void k3_007C7750(x32::Cpu& c) { k3a_007C7750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C7800 = GAME_MEMBER(shakeCockpit); extern "C" void k3_007C7800(x32::Cpu& c) { k3a_007C7800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EDA90 = GAME_MEMBER(leaderWaitsForKamikaze); extern "C" void k3_007EDA90(x32::Cpu& c) { k3a_007EDA90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007EDAD0 = GAME_MEMBER(squadronAmmunition); extern "C" void k3_007EDAD0(x32::Cpu& c) { k3a_007EDAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BB110 = GAME_MEMBER(canRelease); extern "C" void k3_007BB110(x32::Cpu& c) { k3a_007BB110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007BCE20 = GAME_MEMBER(leastTorpedoValue); extern "C" void k3_007BCE20(x32::Cpu& c) { k3a_007BCE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00809DE0 = GAME_MEMBER(dropBeforeIgnition); extern "C" void k3_00809DE0(x32::Cpu& c) { k3a_00809DE0(c); }   // K3 direct target

x32::Rep rows[] = {
    {EXE_ROW(fn::armedPlane::hasOrdnance), "weapon_planes", "hasOrdnanceKind", GAME_MEMBER(hasOrdnanceKind)},
    {EXE_ROW(fn::weapons::BSP_WeaponController_TorpedoRunValue), "weapon_planes", "leastSwimSpeed", GAME_MEMBER(leastSwimSpeed)},
    {EXE_ROW(fn::weapons::BSP_WeaponController_FindReadyRocket), "weapon_planes", "hasReadyRocket", GAME_MEMBER(hasReadyRocket)},
    {0x7B3C00, "weapon_planes", "rocketDistanceIndex", k3a_007B3C00},
    {0x7B9320, "weapon_planes", "carriesBombs", k3a_007B9320},
    {0x7B9480, "weapon_planes", "carriesDroppedRockets", GAME_MEMBER(carriesDroppedRockets)},
    {0x7B9510, "weapon_planes", "firstBomb", k3a_007B9510},
    {0x7BB110, "weapon_planes", "canRelease", k3a_007BB110},
    {0x7BC7A0, "weapon_planes", "bombClearsPlane", k3a_007BC7A0},
    {0x7BCC80, "weapon_planes", "secondsToFall", k3a_007BCC80},
    {0x7BCE20, "weapon_planes", "leastTorpedoValue", k3a_007BCE20},
    {0x7BD120, "weapon_planes", "rocketDropOf", GAME_MEMBER(rocketDropOf)},
    {0x7C1D80, "weapon_planes", "reloadRacks", k3a_007C1D80},
    {0x7C1DE0, "weapon_planes", "rocketsLeft", k3a_007C1DE0},
    {0x7C1EB0, "weapon_planes", "rocketToAim", k3a_007C1EB0},
    {0x7C21D0, "weapon_planes", "bombImpact", k3a_007C21D0},
    {0x7C74A0, "weapon_planes", "startFiring", GAME_MEMBER(startFiring)},
    {0x7C75A0, "weapon_planes", "endFiring", GAME_MEMBER(endFiring)},
    {0x7C7750, "weapon_planes", "isLevelEnough", k3a_007C7750},
    {0x7C7800, "weapon_planes", "shakeCockpit", k3a_007C7800},
    {0x7CD9A0, "weapon_planes", "bayHoldsBomb", GAME_MEMBER(bayHoldsBomb)},
    {0x7ED650, "weapon_planes", "reloadSquadron", GAME_MEMBER(reloadSquadron)},
    {0x7ED7E0, "weapon_planes", "squadronHasBombs", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesBombs>)},
    {0x7ED830, "weapon_planes", "squadronHasMen", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesMen>)},
    {0x7ED880, "weapon_planes", "squadronHasPilotBombs", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesPilotedBomb>)},
    {0x7ED8D0, "weapon_planes", "squadronHasTorpedoes", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesTorpedo>)},
    {0x7ED920, "weapon_planes", "squadronHasRockets", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesRocket>)},
    {0x7ED970, "weapon_planes", "squadronHasDroppedRockets", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesDrivenRockets>)},
    {0x7EDA10, "weapon_planes", "squadronHasDepthCharges", GAME_MEMBER(anyPlane<exe::fn::armedPlane::carriesDepthCharge>)},
    {0x7EDA90, "weapon_planes", "leaderWaitsForKamikaze", k3a_007EDA90},
    {0x7EDAD0, "weapon_planes", "squadronAmmunition", k3a_007EDAD0},
    {0x809DE0, "weapon_planes", "dropBeforeIgnition", k3a_00809DE0},
};
const bool installed = game::install(rows);
extern "C" const x32::Fn k3a_007BCFA0 = GAME_MEMBER(leastSwimSpeed); extern "C" void k3_007BCFA0(x32::Cpu& c) { k3a_007BCFA0(c); }   // K3 direct target: the own row of this table wins at start
}  // namespace
}  // namespace weapons::shots
namespace weapons::own {
float rocketDropOf(const void* plane) { return shots::rocketDropOf(static_cast<const shots::Plane*>(plane)); }
}  // namespace weapons::own
