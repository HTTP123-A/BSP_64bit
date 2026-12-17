// by hand: fix_scene, 15.12.2026; the judge: proven
#include "camera_position_aim_at_target_offset_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_camera_position_aim_at_target_offset {
namespace {
// 794130
Vec3 rowOf(Entity* entity, s32 row) {
    if (entity->worldIsFresh == 0) exe::EntityPose_RefreshWorld(entity);
    const float* m = entity->world.m[row];
    return {m[0], m[1], m[2]};
}
Vec3 minus(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }

// aims ahead of the target: by lead times its distance; without a lead (below 0) the one of the settings counts
void CameraPosition_AimAtTargetOffset(MovCam* self, Entity* target, float lead) {
    if (lead < 0.0f) lead = self->settings->lead;
    const Vec3 way = minus(rowOf(target, 3), self->position);
    const float square = way.y * way.y + way.x * way.x + way.z * way.z;
    const float distance = square > 1e-10 ? std::sqrt(square) : 0.0f;
    const Vec3 forward = rowOf(target, 2);
    const float zoom = self->zoom;
    const Vec3 ahead{forward.x * distance * lead / zoom, forward.y * distance * lead / zoom, forward.z * distance * lead / zoom};
    const Vec3 place = rowOf(target, 3);
    const Vec3 aim = minus({place.x + ahead.x, place.y + ahead.y, place.z + ahead.z}, self->position);
    const float length = exe::Vector3f_Length(&aim);
    const float factor = length > 0.0f ? 1.0f / length : 0.0f;
    self->yaw = -float(std::atan2(double(aim.x * factor), double(aim.z * factor)));
    self->pitch = exe::Geometry_AsinClamped(aim.y * factor);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_CameraPosition_AimAtTargetOffset), "camera_input_camera_position_aim_at_target_offset", "CameraPosition_AimAtTargetOffset", GAME_MEMBER(CameraPosition_AimAtTargetOffset)},
};
extern "C" const x32::Fn k3a_00794130 = GAME_MEMBER(CameraPosition_AimAtTargetOffset); extern "C" void k3_00794130(x32::Cpu& c) { k3a_00794130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
