// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_dogfight_update_approach_calls.h"

namespace game::ai_bot_task_dogfight_update_approach {
namespace {
// 9AAC70
void BotTaskDogfight_UpdateApproach(BotTaskDogfight* self, float seconds) {
    if (self->field_CC == 0) {
        self->field_D0 = 0;
        self->field_D4 = 9999.0f;
        return;
    }
    const auto* target = self->field_B4.get();
    self->field_E4 -= seconds;
    self->field_E8 += seconds;
    if (!target || target->field_5C == 0 || target->field_5D != 0 || target->field_60 != 0 || target->field_5E != 0 || (self->field_D4 > self->field_14->field_230 + 200.0 && 0.0f > self->field_E4)) {
        exe::BotTaskDogfight_SelectTarget(self);
    }
    auto* pose = self->entityPose_4.get();
    if (pose->worldValid == 0) exe::EntityPose_RefreshWorld(pose);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(self, 0, {&place});
    Vec3 way{aim->x - pose->field_FC, aim->y - pose->field_100, aim->z - pose->field_104};
    self->field_D4 = exe::Vector3_LengthFloatThreshold(&way);
    way.y = 0.0f;
    self->field_D8 = exe::Vector3_LengthFloatThreshold(&way);
    // near enough for the fight; the limit is 150 m wider once it has begun
    bool near = false;
    if (self->field_B4) {
        const float wider = self->field_D0 == 0 ? 0.0f : 150.0f;
        near = double(exe::GameTuning_GetSingleton(0)->field_644) * self->field_24 + wider > self->field_D4;
    }
    float time = 0.0f;
    if (near) {
        const double distance = self->field_D4;
        self->field_D0 = 1;
        time = distance / exe::Unit_MinKind21ComponentSpeed(self->entityPose_4);
        if (0.0f > time) time = 0.0f;
        else if (time > 30.0f) time = 30.0f;
    }
    else {
        self->field_D0 = 0;
    }
    self->field_70 = time;
    exe::BotApproachTargetRef_Update(&self->field_2C, seconds);
    // the target as the pilot sees it
    pose = self->entityPose_4.get();
    if (pose->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(pose);
        pose->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&pose->field_110, &pose->world);
    }
    Vec3 seen{};
    exe::Vector3f_TransformAffinePoint(callVirtual<Vec3*>(self, 0, {&place}), &seen, &pose->field_110);
    self->field_EC = seen.x;
    self->field_F0 = seen.y;
    self->field_F4 = seen.z;
    const float ahead = 1.0f > self->field_F4 ? 1.0f : self->field_F4;
    self->field_F8 = self->field_EC / ahead;
    self->field_FC = self->field_F0 / ahead;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskDogfight_UpdateApproach), "ai_bot_task_dogfight_update_approach", "BotTaskDogfight_UpdateApproach", GAME_MEMBER(BotTaskDogfight_UpdateApproach)},
};
const bool installed = install(rows);
}  // namespace
}
