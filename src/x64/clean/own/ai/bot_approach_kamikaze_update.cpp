// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_kamikaze_update_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_kamikaze_update {
namespace {
// 9AF0A0
void BotApproachKamikaze_Update(BotApproachKamikaze* self, float seconds) {
    auto* child_1C = self->field_1C.get();
    self->field_58 = 1;
    auto* botApproachTargetRef = &self->field_68;
    child_1C->field_34 = 0.0f;
    child_1C->field_38 = 0.0f;
    exe::BotApproachTargetRef_Update(botApproachTargetRef, seconds);
    auto* child_18 = self->field_68.field_18.get();
    self->field_5C = self->field_5D;
    if (child_18) {
        if (callVirtual<bool>(child_18, 23, {14})) {
            botApproachTargetRef->field_50 = 0.0f;
            botApproachTargetRef->field_4C = 0.0f;
            botApproachTargetRef->field_48 = 0.0f;
            botApproachTargetRef->field_41 = 1;
        }
        auto* profile = self->profile.get();
        if (profile->worldValid == 0) exe::EntityPose_RefreshWorld(profile);
        Vec3 place{};
        const auto* aim = callVirtual<Vec3*>(self, 0, {&place});
        const Vec3 way{aim->x - profile->field_FC, 0.0f, aim->z - profile->field_104};
        self->field_54 = exe::Vector3_LengthFloatThreshold(&way);
        float speed = callVirtualFloat(self->profile.get(), 129);
        if (10.0f > speed) speed = 10.0f;
        const float distance = self->field_54;
        self->field_60 = distance / speed;
        float time = self->field_60;
        if (2.0f > time) time = 2.0f;
        else if (time > 5.0f) time = 5.0f;
        if (0.0f > time) time = 0.0f;
        else if (time > 30.0f) time = 30.0f;
        self->field_68.field_44 = time;
        if (self->field_5D == 0) self->field_5C = self->field_48 > distance;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachKamikaze_Update), "ai_bot_approach_kamikaze_update", "BotApproachKamikaze_Update", GAME_MEMBER(BotApproachKamikaze_Update)},
};
extern "C" const x32::Fn k3a_009AF0A0 = GAME_MEMBER(BotApproachKamikaze_Update); extern "C" void k3_009AF0A0(x32::Cpu& c) { k3a_009AF0A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
