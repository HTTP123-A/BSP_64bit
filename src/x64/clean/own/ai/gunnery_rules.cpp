// gunnery_rules.cpp - may a gun category of a unit fire at a target?
//   mayFireAtKind (862820)   the target is in the world, its kind is on the lists of the category, and a submarine is at the right depth for these guns
//   isInReach (863990)       the category may fire at the target (planes, others: 8633D0) and it is inside the range of its guns
// Ours: the machine guns of a landing craft take the shore (craft_guns.h, [assault] craft_mg); at night nobody
// fires at what only the script knows (radar_contacts.h, [realism] radar_contact).
#include "gunnery_ai.h"
#include "craft_guns.h"
#include "radar_contacts.h"

namespace ai_gunnery_rules {
namespace {
using namespace ::game;
using namespace ::game::ai;
namespace fn = ::game::exe::fn;

constexpr float kLeaderHandicapM = 100.0f;                                   // the leader of a squadron counts as this much farther away: its wingmen are shot at first
bool isUnderWater(const Unit* submarine) { return !callVia<bool>(k3_00852820, fn::entity::isAtTorpedoDepth, submarine); }   // too deep for guns, deep enough for depth charges

// 862820
bool mayFireAtKind(const GunneryAi* self, s32 category, const Unit* target) {
    if (!target->inWorld || target->dead || target->dying || target->removed) return false;
    if (!self->mayFireAt[category][target->classId] || rankOf(category, target) == 0) return false;
    if (category == kTorpedoTubes && (!isKind(target, kShip) || isKind(target, kTorpedoBoat))) return false;
    if (!isKind(target, kSubmarine) || category == kTorpedoTubes) return true;
    const bool takesDivers = category == kDepthCharges || category == kDepthChargeThrowers;
    return isUnderWater(target) == takesDivers;
}

// 863990 (distance in m, by which the guns choose among targets of the same kind; written even when the target is out of range)
bool isInReach(const GunneryAi* self, s32 category, const Unit* target, float* distance) {
    const ArmedUnit* const unit = self->unit.get();
    const CraftGuns craft = craftGunAim(unit, category, target);
    if (craft == CraftGuns::kRefuse) return false;
    if (!mayFireUnseen(unit, category, target)) return false;
    if (craft != CraftGuns::kShore && !callVia<bool>(k3_008633D0, fn::weapons::BSP_UnitGunneryAi_CategoryAcceptsTarget, self, {category, target})) return false;
    if (!unit || !isKind(unit, kVehicle)) return false;
    const Vec3& there = positionOf(target);
    const Vec3& here = positionOf(unit);
    const Vec3 gap{here.x - there.x, here.y - there.y, here.z - there.z};
    *distance = callFloatVia(k3_0042B2F0, fn::math::length, &gap);
    if (*distance >= unit->range[category]) return false;
    if (isKind(target, kPlane) && callVia<bool>(k3_007B8AD0, fn::plane::isLeader, target)) *distance += kLeaderHandicapM;
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_TargetClassAllowed), "ai_gunnery_rules", "mayFireAtKind", GAME_MEMBER(mayFireAtKind)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_ScoreCandidate), "ai_gunnery_rules", "isInReach", GAME_MEMBER(isInReach)},
};
extern "C" const x32::Fn k3a_00862820 = GAME_MEMBER(mayFireAtKind); extern "C" void k3_00862820(x32::Cpu& c) { k3a_00862820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00863990 = GAME_MEMBER(isInReach); extern "C" void k3_00863990(x32::Cpu& c) { k3a_00863990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace ai_gunnery_rules
