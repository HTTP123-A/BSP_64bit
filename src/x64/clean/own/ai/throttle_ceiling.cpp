// throttle_ceiling.cpp - how much throttle a computer's ship may use while it is in a formation (9F4DA0), and how narrow it may turn. By hand out of
// generated_ai/xai9f3ba0e_01.cpp (24.12.2026), for one reason: the speeds in it are those a submarine makes at its present depth (own/ships/depth_speed.h).
#include "own/ai/driver_state.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "own/generated_ai/xai9f3ba0e_calls.h"
#include "own/ships/depth_speed.h"
#include "own/auto/plain_support.h"
#include <algorithm>

namespace game::xai9f3ba0e {
namespace {
UnitGroup* groupOf(const void* ship) { return pointer<UnitGroup>(::units::roleOf(ship).group); }
// the speed of the slowest member. The exe keeps the smallest speed on the surface (70DA00: once, when the members change). Ours [realism] sub_speed: with a
// submerged member the speeds of now (all members of a ship's formation are ships; a boat of our time is faster below than above, so the kept one is no bound)
float ceilingOf(UnitGroup* group) {
    constexpr u32 kFirstMember = 24, kMemberBytes = 52, kMembers = 1272, kClass = 1336, kTopSpeed = 1280;   // hex 0x18, 0x34, 0x4F8, 0x538, 0x500
    float now = 9999999.0f;
    bool isBelow = false;
    for (s32 i = 0; i < at<s32>(group, kMembers); ++i) {
        const void* member = pointer<void>(at<u32>(group, kFirstMember + i * kMemberBytes));
        if (!member) continue;
        const float share = ::ships::shareAtDepth(member);                  // 1 without the key, for a ship and on the surface
        isBelow |= share != 1.0f;
        now = std::min(now, share * at<float>(pointer<void>(at<u32>(member, kClass)), kTopSpeed));
    }
    const float kept = exe::UnitGroup_GetSpeedCeiling(group);
    return isBelow ? now : kept;
}
double topSpeedOf(ShipAi* self) {                                           // ours [realism] sub_speed: at its depth
    return ::ships::speedAtDepth(self->ship.get(), exe::UnitInstance_GetReferenceSpeed(self->ship));
}

// a follower: the throttle that its place asks for, up to a quarter more than full speed when the formation is that fast
void limitFollower(ShipAi* self) {
    constexpr double kCatchUp = 6.70421028137207;                            // metres per second that it may be faster than the formation
    exe::UnitGunneryAi_SetFlag7DClearGunTargets(self->ship->unitGunneryAi_6DC, 1);
    const double fastest = ceilingOf(groupOf(self->ship.get())) + kCatchUp;
    float share = float(fastest / topSpeedOf(self)), low = 1.0f, high = 1.25f;
    const float most = exe::Math_ClampFloatByRef(&share, &low, &high);
    if (const game::ai::Station& station = game::ai::stationOf(advance(self, 8)); station.isKept != 0) {
        const float throttle = station.throttle;
        const bool against = self->field_364 == 1 ? throttle < 0.0f : throttle > 0.0f;                       // ? the place asks for the other way
        self->field_34C = self->field_364 == 1 ? (against ? -throttle : throttle) : (against ? throttle : -throttle);
        self->field_374 = against;
        if (self->field_34C > most) self->field_34C = most;
    }
    const double widest = exe::UnitGroup_GetMaxFollowerTurnRadius(groupOf(self->ship.get())) * 1.25;
    const float ofGroup = float(widest / exe::ShipClass_GetTurnRadius(self->type.get())), ofSize = float(exe::ShipClass_GetTurnRadius(self->type.get()) / 200.0);
    part<float>(self->field_350.field_0, 0) = ofGroup > ofSize ? ofSize : ofGroup;
    exe::Math_ClampInPlace(&self->field_350, &low, &high);
}
// the leader: not faster than its slowest ship, and wide turns when somebody behind it needs them
void limitLeader(ShipAi* self) {
    const float published = exe::UnitGroup_ReduceMemberSpeeds(groupOf(self->ship.get())), ceiling = ceilingOf(groupOf(self->ship.get()));
    const float slowest = published > ceiling ? ceiling : published, most = float(slowest / topSpeedOf(self));
    if (self->field_34C > most) self->field_34C = most;
    UnitGroup* group = groupOf(self->ship.get());
    const double own = exe::ShipClass_GetTurnRadius(self->type);
    const float share = float(own / (exe::UnitGroup_GetMaxFollowerTurnRadius(group) * 1.2000000476837158));
    part<float>(self->field_350.field_0, 0) = 0.75f > share ? 0.75f : share > 1.0f ? 1.0f : share;
}
void ShipAi_ThrottleCeilingStep(ShipAi* self, float x1) {
    const s32 blocked = self->field_B38;
    part<float>(self->field_350.field_0, 0) = 1.0f;
    if (blocked == 0) {
        self->field_34C = self->mostThrottle > self->field_34C ? self->field_34C : self->mostThrottle;
        if (exe::UnitInstance_IsOccupantOwner(self->ship)) limitLeader(self);
        else if (exe::Unit_IsFormationFollower(self->ship)) limitFollower(self);
    }
    exe::ShipAi_DriveOrderRing(advance(self, 8), x1);
}
x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_ShipAi_ThrottleCeilingStep), "ai_throttle_ceiling", "ShipAi_ThrottleCeilingStep", GAME_MEMBER(ShipAi_ThrottleCeilingStep)},
};
extern "C" const x32::Fn k3a_009F4DA0 = GAME_MEMBER(ShipAi_ThrottleCeilingStep); extern "C" void k3_009F4DA0(x32::Cpu& c) { k3a_009F4DA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::xai9f3ba0e
