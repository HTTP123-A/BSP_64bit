// xai419930_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai419930_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout419930 {
namespace {
// 9F5860
Object_27* AutoTargetIterator_GetCandidate(Object_26* self) {
    auto* child_4 = self->field_4.get();
    if (child_4 < self->autoTarget_0->retainedScore.get()) return child_4;
    return self->field_4.get();
}

// 9F5B70
void AutoTarget_ScoreCandidate(AutoTarget* self, EntityPose* entityPose) {
    const s32 result = callVirtual<s32>(entityPose, 23, {6});
    if (u8(result) != 0) {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result);
        if (!exe::Game_PointOutsideMapBounds(g_E188A8, &entityPose->field_FC) || !exe::Unit_CommandBlocksAutoAction(entityPose, 0)) {
            auto* thinkCountdown = self->thinkCountdown.get();
            Object_26 local{};
            local.autoTarget_0.address = addressOf(self);
            local.field_4.address = addressOf(thinkCountdown);
            s32 value = 1;
            s32 result2{};
            for (;;) {
                auto* retainedScore = self->retainedScore.get();
                if (thinkCountdown == retainedScore) {
                    local.field_4.address = addressOf(thinkCountdown);
                    return;
                }
                if (entityPose->field_5D == 0) {
                    result2 = callVirtual<s32>(entityPose, 23, {thinkCountdown->field_4});
                    if (u8(result2) != 0) break;
                }
                ++value;
                thinkCountdown = advance(thinkCountdown, 8);
            }
            const s32 worldValid = entityPose->worldValid;
            local.field_4.address = addressOf(thinkCountdown);
            if (worldValid == 0) result2 = exe::EntityPose_RefreshWorld(entityPose, result2);
            auto* entityPose_14 = self->entityPose_14.get();
            if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, result2);
            Vector3 vector3{};
            vector3.field_0 = entityPose_14->field_FC - entityPose->field_FC;
            vector3.field_4 = entityPose_14->field_100 - entityPose->field_100;
            vector3.field_8 = entityPose_14->field_104 - entityPose->field_104;
            const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
            if (self->field_10 > lengthFloatThreshold) {
                auto* thinkCountdown2 = self->thinkCountdown.get();
                const s32 value2 = thinkCountdown2 ? s32(self->retainedScore.address - addressOf(thinkCountdown2)) >> 3 : 0;
                const float x = float(value2 - value) * 1e+04f - lengthFloatThreshold;
                if (x > self->field_1C && exe::AutoTarget_OwnerCanEngageKind(self->entityPose_14, entityPose)) {
                    self->entityPose_18.address = addressOf(entityPose);
                    self->field_1C = x;
                    auto* result3 = exe::function_9F5860(&local);
                    self->field_20 = result3->field_0;
                }
            }
        }
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_9F5860), "lanec_shared_ai", "AutoTargetIterator_GetCandidate", GAME_MEMBER(AutoTargetIterator_GetCandidate)},
    {EXE_ROW(fn::autoTarget::scoreCandidate), "lanec_shared_ai", "AutoTarget_ScoreCandidate", GAME_MEMBER(AutoTarget_ScoreCandidate)},
};
extern "C" const x32::Fn k3a_009F5860 = GAME_MEMBER(AutoTargetIterator_GetCandidate); extern "C" void k3_009F5860(x32::Cpu& c) { k3a_009F5860(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
