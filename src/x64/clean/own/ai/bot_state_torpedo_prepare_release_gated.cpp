// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_torpedo_prepare_release_gated_calls.h"
#include "own/shared/attack_trace.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_state_torpedo_prepare_release_gated {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 9D25A0
void BotStateTorpedoPrepare_ReleaseGated(BotStateTorpedoPrepare* self, bool atOnce) {
    auto* approach = self->botApproachTorpedo_4.get();
    if (atOnce) {
        exe::Unit_RequestOrdnanceRelease(approach->unit_4);
        --self->botApproachTorpedo_4->field_2C;
        return;
    }
    auto* unit = approach->unit_4.get();
    if (unit->poseIsFresh == 0) exe::EntityPose_RefreshWorld(unit);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(approach, 0 /* GetAimPoint */, {&place});
    const float x = aim->x - unit->worldPosition, z = aim->z - unit->field_104;
    unit = self->botApproachTorpedo_4->unit_4.get();
    const float turn = exe::Math_SubtractWrappedAngle(headingOf(x, z), callVirtualFloat(unit, 20));
    const float error = turn > 0.0f ? turn : -turn;
    approach = self->botApproachTorpedo_4.get();
    const float time = exe::BotApproachTorpedo_TimeToTarget(approach);
    if (attack_trace::listener) attack_trace::listener->torpedo(self, time, error, true);
    if (!(2.0f > time)) return;
    if (!(exe::Math_InterpolateClamped(1.0f, 1.0471976f, 2.0f, 0.5235988f, time) > error)) return;        // 60 degrees .. 30 degrees
    unit = approach->unit_4.get();
    if (!(0.6108653f > unit->field_C68)) return;        // 35 degrees
    exe::Unit_RequestOrdnanceRelease(unit);
    --self->botApproachTorpedo_4->field_2C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotStateTorpedoPrepare_ReleaseGated), "ai_bot_state_torpedo_prepare_release_gated", "BotStateTorpedoPrepare_ReleaseGated", GAME_MEMBER(BotStateTorpedoPrepare_ReleaseGated)},
};
extern "C" const x32::Fn k3a_009D25A0 = GAME_MEMBER(BotStateTorpedoPrepare_ReleaseGated); extern "C" void k3_009D25A0(x32::Cpu& c) { k3a_009D25A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
