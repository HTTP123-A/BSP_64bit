// by hand: fix_ai, 15.12.2026; the judge: proven
#include "own/shared/attack_trace.h"
#include "bot_state_depth_charge_done_tick_calls.h"

namespace game::ai_bot_state_depth_charge_done_tick {
namespace {
// 9A4940
// drops the rest of the stick of depth charges, then follows the leader again
void BotStateDepthChargeDone_Tick(BotStateDepthChargeDone* self, float seconds) {
    exe::BotStateFollow_Tick(self, seconds);
    auto* approach = self->approach.get();
    auto* leader = approach->control->leader.get();
    if (self->nextRelease > 0.0f) {
        approach->field_78 = 3;
        self->approach->bot->field_40 = 0.0f;
        self->approach->field_76 = 1;
        self->nextRelease -= seconds;
        approach = self->approach.get();
        if (approach->field_60 > 400.0f) self->nextRelease = -1.0f;
        const bool wait = !(0.0f >= self->nextRelease) && !(float(approach->field_5C + approach->field_58) > approach->field_60) && !(approach->turnSize > 1.5f);
        if (attack_trace::listener) attack_trace::listener->event(approach->unit.address,
            "event=gate gate=depth_done nextRelease=%.9g chargesLeft=%d turnSize=%.9g slow58=%.9g bend5C=%.9g closing60=%.9g test.release_due=%d",
            self->nextRelease, self->chargesLeft, approach->turnSize, approach->field_58, approach->field_5C, approach->field_60, !wait);
        if (wait) {        // level, with a small turn towards the target
            approach->command->field_2BC = 0.0f;
            approach->command->field_2D0 = 2;
            approach = self->approach.get();
            float turn = approach->turn;
            const float most = 0.3f, least = -0.3f;
            exe::Math_ClampInPlace(&turn, &least, &most);
            const float heading = exe::Math_AddWrappedAngle(callVirtualFloat(approach->unit.get(), 20 /* GetHullHeading */), turn);
            auto* command = self->approach->command.get();
            command->heading = heading;
            command->field_2CC = 2;
            return;
        }
        exe::Unit_RequestOrdnanceRelease(approach->unit);
        --self->approach->charges;
        --self->chargesLeft;
        if (self->chargesLeft <= 0) self->nextRelease = -1.0f;
        exe::BotApproachDepthCharge_UpdateStickHalfLength(self->approach);
        if (self->chargesLeft > 0) self->nextRelease = 0.3f;
        return;
    }
    const float turnRate = exe::GameTuning_GetSingleton(0)->field_66C;
    self->approach->bot->field_40 = turnRate;
    if (!leader) return;
    self->approach->field_76 = leader->sides[g_localSide].field_0;
    if (leader->worldValid == 0) exe::EntityPose_RefreshWorld(leader);
    const float height = leader->place.y;
    if (height > 400.0f) {
        self->speedShare = 1.0f;
        return;
    }
    approach = self->approach.get();
    if (leader->worldValid == 0) exe::EntityPose_RefreshWorld(leader);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(approach, 0, {&place});
    const Vec2 way{aim->x - leader->place.x, aim->z - leader->place.z};
    const float heading = exe::Geometry_HeadingAngle(&way);
    const float turn = exe::Math_SubtractWrappedAngle(callVirtualFloat(leader, 20 /* GetHullHeading */), heading);
    const float turnSize = turn > 0.0f ? turn : -turn;
    const auto* tuning = exe::GameTuning_GetSingleton(0);
    approach = self->approach.get();
    const float distance = exe::Vector2f_LengthWithCutoff(&way);
    const double byTurn = exe::Math_InterpolateClamped(0.5f, 1.0f, 1.5f, 0.2f, turnSize);
    const float reach = (double(approach->field_24) * tuning->field_4A8 + approach->planeClass->field_268) * byTurn;
    const float reachHere = double(exe::Math_InterpolateClamped(250.0f, 1.0f, 400.0f, 0.01f, height)) * reach;
    self->speedShare = exe::Math_InterpolateClamped(1.1f, 1.0f, 0.4f, 0.0f, distance / reachHere);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDepthChargeDone_Tick), "ai_bot_state_depth_charge_done_tick", "BotStateDepthChargeDone_Tick", GAME_MEMBER(BotStateDepthChargeDone_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
