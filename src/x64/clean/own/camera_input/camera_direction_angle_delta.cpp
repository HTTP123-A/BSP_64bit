// by hand: fix_scene, 15.12.2026; the judge: proven
#include "camera_direction_angle_delta_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_camera_direction_angle_delta {
namespace {
// 794750
Vec3 normalized(const Vec3& v) {
    const float length = exe::Vector3f_Length(&v);
    const float factor = length > 0.0f ? 1.0f / length : 0.0f;
    return {v.x * factor, v.y * factor, v.z * factor};
}
float turn(float from, float to) { return exe::isFinite(from) && exe::isFinite(to) ? exe::Math_SubtractWrappedAngle(to, from) : 0.0f; }

// the angles from one direction to another one, both given by value
Angles* Camera_DirectionAngleDelta(Angles* result, float fromX, float fromY, float fromZ, float toX, float toY, float toZ) {
    const Vec3 from = normalized({fromX, fromY, fromZ}), to = normalized({toX, toY, toZ});
    const float fromYaw = float(std::atan2(double(from.x), double(from.z)));
    const float toYaw = float(std::atan2(double(to.x), double(to.z)));
    const float yaw = turn(fromYaw, toYaw);
    const float fromPitch = exe::Geometry_AsinClamped(from.y);
    const float toPitch = exe::Geometry_AsinClamped(to.y);
    const bool known = exe::isFinite(fromPitch) && exe::isFinite(toPitch);
    result->pitch = known ? -exe::Math_SubtractWrappedAngle(toPitch, fromPitch) : 0.0f;
    result->yaw = yaw;
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::directionAngleDelta), "camera_input_camera_direction_angle_delta", "Camera_DirectionAngleDelta", GAME_MEMBER(Camera_DirectionAngleDelta)},
};
extern "C" const x32::Fn k3a_00794750 = GAME_MEMBER(Camera_DirectionAngleDelta); extern "C" void k3_00794750(x32::Cpu& c) { k3a_00794750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
