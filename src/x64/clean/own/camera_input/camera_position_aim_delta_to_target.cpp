// by hand: fix_network, 15.12.2026; the judge: proven
#include "camera_position_aim_delta_to_target_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_camera_position_aim_delta_to_target {
namespace {
// 794910
Camera* CameraPosition_AimDeltaToTarget(CameraPosition* self, Camera* camera, EntityPose* entityPose, float x_54) {
    if (0.0f > x_54) x_54 = self->field_4D0->field_54;
    Vec3 place{};
    Vector3 vector3{};
    float x{};
    if (self->field_4B4 == 0) {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose);
        const s32 worldValid = entityPose->worldValid;
        const float x2 = entityPose->field_100 - self->field_A8;
        const float x3 = entityPose->field_104 - self->field_AC;
        vector3.field_0 = entityPose->field_FC - self->field_A4;
        vector3.field_4 = x2;
        vector3.field_8 = x3;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose);
        const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
        const float x_460 = self->field_460;
        const float x4 = lengthFloatThreshold * entityPose->field_EC * x_54 / x_460;
        const float x5 = entityPose->field_F0 * lengthFloatThreshold * x_54 / x_460;
        const float x6 = x_54 * lengthFloatThreshold * entityPose->field_F4 / x_460;
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose);
        const float x7 = entityPose->field_100 + x5 - self->field_A8;
        x = entityPose->field_104 + x6 - self->field_AC;
        place.x = entityPose->field_FC + x4 - self->field_A4;
        place.y = x7;
    }
    else {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose);
        exe::Vector3f_TransformAffinePoint(&self->field_4B8, &vector3, &entityPose->world);
        const float x8 = vector3.field_4 - self->field_A8;
        x = vector3.field_8 - self->field_AC;
        place.x = vector3.field_0 - self->field_A4;
        place.y = x8;
    }
    place.z = x;
    const s32 x9 = bitsOf(place.x);
    const s32 y = bitsOf(place.y);
    const s32 z = bitsOf(place.z);
    exe::Camera_DirectionAngleDelta(camera, self->field_94, self->field_98, self->field_9C, x9, y, z);
    return camera;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_CameraPosition_AimDeltaToTarget), "camera_input_camera_position_aim_delta_to_target", "CameraPosition_AimDeltaToTarget", GAME_MEMBER(CameraPosition_AimDeltaToTarget)},
};
extern "C" const x32::Fn k3a_00794910 = GAME_MEMBER(CameraPosition_AimDeltaToTarget); extern "C" void k3_00794910(x32::Cpu& c) { k3a_00794910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
