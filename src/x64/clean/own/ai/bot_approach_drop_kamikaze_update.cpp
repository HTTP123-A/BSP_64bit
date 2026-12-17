// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_drop_kamikaze_update_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_drop_kamikaze_update {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 9ADE00
void BotApproachDropKamikaze_Update(BotApproachDropKamikaze* self, float seconds) {
    exe::BotApproachTargetRef_Update(&self->field_30, seconds);
    self->field_A8 = self->field_C->field_398;
    self->field_C1 = exe::WeaponController_HasDropKamikazeOrdnance(self->roundsPending2c, 0);
    if (self->field_48 == 0) {        // no target
        self->field_C0 = 0;
        return;
    }
    auto* unit = self->roundsPending2c.get();
    if (unit->field_C8 == 0) exe::EntityPose_RefreshWorld(unit);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(self, 0, {&place});
    const float x = aim->x - unit->field_FC, z = aim->z - unit->field_104;
    const float squared = double(x) * x + double(z) * z;
    const float distance = squared > 1e-10 ? std::sqrt(squared) : 0.0f;
    self->field_B4 = distance;
    self->field_B8 = headingOf(x, z);
    const auto together = [self] { return self->field_C->field_369 != 0 && g_E17BF2 != 0; };
    if (self->field_C0 == 0) self->field_C0 = self->field_AC > distance;
    else self->field_C0 = together() || self->field_AC + 100.0 > distance;        // near: stays so up to 100 m more
    if (self->field_C1 != 0 || together()) return;
    // without a bomb only the leader attacks, and planes that are nearer to him than field_B0
    auto* leader = self->field_C->weaponController_3D0.get();
    if (leader == self->roundsPending2c.get()) {
        self->field_C0 &= 1;
        return;
    }
    if (leader->field_C8 == 0) exe::EntityPose_RefreshWorld(leader);
    const float leaderX = leader->field_FC, leaderZ = leader->field_104;
    aim = callVirtual<Vec3*>(self, 0, {&place});
    const float fromLeaderX = aim->x - leaderX, fromLeaderZ = aim->z - leaderZ;
    const float leaderSquared = double(fromLeaderX) * fromLeaderX + double(fromLeaderZ) * fromLeaderZ;
    self->field_C0 &= double(self->field_B0) * self->field_B0 > leaderSquared;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_Update), "ai_bot_approach_drop_kamikaze_update", "BotApproachDropKamikaze_Update", GAME_MEMBER(BotApproachDropKamikaze_Update)},
};
extern "C" const x32::Fn k3a_009ADE00 = GAME_MEMBER(BotApproachDropKamikaze_Update); extern "C" void k3_009ADE00(x32::Cpu& c) { k3a_009ADE00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
