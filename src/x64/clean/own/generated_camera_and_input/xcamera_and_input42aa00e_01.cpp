// xcamera_and_input42aa00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input42aa00e_calls.h"
#include "own/camera_input/view_bridge.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input42aa00e {
namespace {
// 42AA00
void Camera_SetAngles(Camera* self, float yaw, float pitch, s32 snap) {
    self->field_384 = yaw;
    self->field_398 = pitch;
    auto& pose = ::camera_input::mode(self);
    if (u8(snap)) {
        self->field_38C = yaw;
        pose.slide = pitch;
    }
    pose.offset = self->field_394 = u8(snap) ? 1.0f : 5.0f;
    ::camera_input::publish(self);
}

// 42AE20
Vec3* Vector3f_DivideScalarTo(Vector3f* self, Vec3* out, float s) {
    out->x = self->field_0 / s;
    out->y = self->field_4 / s;
    out->z = self->field_8 / s;
    return out;
}

// 42AEE0
Vector3f* Vector3f_SubtractInPlace(Vector3f* self, Vec3* to) {
    self->field_0 -= to->x;
    self->field_4 -= to->y;
    self->field_8 -= to->z;
    return self;
}

// 42B220
float Vector3f_Dot(Vector3f* self, Vec3* to) {
    const float x = self->field_4 * to->y + self->field_0 * to->x + self->field_8 * to->z;
    return x;
}

// 42B450
Matrix* Matrix_SetRotationXNegated(Matrix* self, s32 arg1) {
    Object_4 local{};
    local.field_0 = floatOf(arg1);
    local.field_0 = -0.0f - local.field_0;
    struct { Matrix part; u8 rest[60]; } matrix_{};
    Matrix& matrix = matrix_.part;
    exe::Matrix_Copy4x4X87(self, exe::Matrix_BuildRotationX(&matrix, &local));
    return self;
}

// 42B680
Matrix* Matrix_Assign(Matrix* self, s32 arg1) {
    exe::Matrix_Copy4x4X87(self, arg1);
    return self;
}

void CameraMover_ClampZoom(::camera_input::MoverShell* camera, float minimum) {
    ::camera_input::mover(camera).clamp(minimum);
    ::camera_input::publish(camera);
}

u32 applyZoom(::camera_input::MoverShell* camera) {
    auto& pose = ::camera_input::mode(camera);
    // The binocular option patches the branch after the raised flag test.
    const bool movement = *pointer<u8>(game::exe::fn::camera::BSP_CameraMover_ApplyZoom + 13) == 116;
    const auto answer = pose.apply(movement, [&](auto& direction) {
        using Direction = ::camera_input::MoverPose::Vector3;
        OnGameStack<Direction, sizeof(Direction)> local;
        *local.get() = direction;
        ::camera_input::publish(camera);
        const u32 result = callVia<u32>(k3_0042B260, game::exe::fn::math::normalize, local.get());
        direction = *local.get();
        return result;
    });
    ::camera_input::publish(camera);
    return answer;
}

// 42C4C0
void CameraMover_SetShake(CameraMover* self, float x1, float x2, float x3, float x4, float x5, float x6) {
    self->field_1D0 = x1;
    self->field_1D4 = x2;
    self->field_1D8 = x3;
    self->field_1DC = x4;
    self->field_1E0 = x5;
    self->field_1E4 = x6;
}

// 42CD00
Vec3* Camera_GetEyeOffset(Camera* self, Vec3* to) {
    auto* child_538 = self->field_388->field_538.get();
    const float x = child_538->field_16C + self->field_3B8;
    to->x = 0.0f;
    const float x2 = -0.0f - child_538->field_168;
    to->y = x;
    to->z = x2;
    return to;
}

// 42E3D0
// to polish: 2 places without a name
bool CameraMover_FrustumContainsPoint(CameraMover* self, Vec3* to) {
    exe::CameraMover_BuildFrustumPlanes(self);
    const float y = to->y;
    const float x = to->x;
    const float z = to->z;
    auto* object = &self->field_200;
    s32 value = 0;
    for (;;) {
        const float x2 = at<float>(object, -8) * x + at<float>(object, -4) * y + object->field_0 * z;
        if (x2 > object->field_4) return false;
        ++value;
        object = advance(object, 16);
        if (value >= 6) return true;
    }
}

// 42F650
void CameraMover_SetTarget(CameraMover* self, EntityPose* unit2) {
    auto* entityPose_3AC = self->entityPose_3AC.get();
    if (entityPose_3AC) exe::Observer_UnregisterPair(entityPose_3AC, &self->field_10);
    self->entityPose_3AC.address = addressOf(unit2);
    if (unit2) exe::Observer_RegisterPair(unit2, &self->field_10);
    auto* observer_14 = self->field_3B0.observer_14.get();
    auto* object = &self->field_3B0;
    if (observer_14) {
        exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = 0;
    }
    self->field_3D4 = 0.0f;
    self->field_3D8 = 0;
}

extern "C" const x32::Fn k3a_0042C450 = GAME_MEMBER(CameraMover_ClampZoom); extern "C" void k3_0042C450(x32::Cpu& c) { k3a_0042C450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042C610 = GAME_MEMBER(applyZoom);
extern "C" void k3_0042C610(x32::Cpu& c) { k3a_0042C610(c); }
extern "C" const x32::Fn k3a_0042AA00 = GAME_MEMBER(Camera_SetAngles); extern "C" void k3_0042AA00(x32::Cpu& c) { k3a_0042AA00(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_CameraMover_ApplyZoom), "b8", "CameraMover_ApplyZoom", k3a_0042C610},
    {EXE_ROW(fn::camera::BSP_Camera_SetAngles), "auto_camera_and_input", "Camera_SetAngles", k3a_0042AA00},
    {EXE_ROW(fn::other::BSP_Vector3f_DivideScalarTo), "auto_camera_and_input", "Vector3f_DivideScalarTo", GAME_MEMBER(Vector3f_DivideScalarTo)},
    {EXE_ROW(fn::other::BSP_Vector3f_SubtractInPlace), "auto_camera_and_input", "Vector3f_SubtractInPlace", GAME_MEMBER(Vector3f_SubtractInPlace)},
    {EXE_ROW(fn::other::BSP_Vector3f_Dot), "auto_camera_and_input", "Vector3f_Dot", GAME_REGISTERS(Vector3f_Dot)},
    {EXE_ROW(fn::other::BSP_Matrix_SetRotationXNegated), "auto_camera_and_input", "Matrix_SetRotationXNegated", GAME_MEMBER(Matrix_SetRotationXNegated)},
    {EXE_ROW(fn::other::BSP_Matrix_Assign_0042B680), "auto_camera_and_input", "Matrix_Assign", GAME_MEMBER(Matrix_Assign)},
    {EXE_ROW(fn::camera::BSP_CameraMover_ClampZoom), "auto_camera_and_input", "CameraMover_ClampZoom", k3a_0042C450},
    {EXE_ROW(fn::camera::BSP_CameraMover_SetShake), "auto_camera_and_input", "CameraMover_SetShake", GAME_MEMBER(CameraMover_SetShake)},
    {EXE_ROW(fn::camera::BSP_Camera_GetEyeOffset), "auto_camera_and_input", "Camera_GetEyeOffset", GAME_MEMBER(Camera_GetEyeOffset)},
    {EXE_ROW(fn::camera_and_input::CameraMover_FrustumContainsPoint), "auto_camera_and_input", "CameraMover_FrustumContainsPoint", GAME_MEMBER(CameraMover_FrustumContainsPoint)},
    {EXE_ROW(fn::ai::BSP_CameraMover_SetTarget), "auto_camera_and_input", "CameraMover_SetTarget", GAME_MEMBER(CameraMover_SetTarget)},
};
extern "C" const x32::Fn k3a_0042B450 = GAME_MEMBER(Matrix_SetRotationXNegated); extern "C" void k3_0042B450(x32::Cpu& c) { k3a_0042B450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042B680 = GAME_MEMBER(Matrix_Assign); extern "C" void k3_0042B680(x32::Cpu& c) { k3a_0042B680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042F650 = GAME_MEMBER(CameraMover_SetTarget); extern "C" void k3_0042F650(x32::Cpu& c) { k3a_0042F650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042AE20 = GAME_MEMBER(Vector3f_DivideScalarTo); extern "C" void k3_0042AE20(x32::Cpu& c) { k3a_0042AE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042C4C0 = GAME_MEMBER(CameraMover_SetShake); extern "C" void k3_0042C4C0(x32::Cpu& c) { k3a_0042C4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042CD00 = GAME_MEMBER(Camera_GetEyeOffset); extern "C" void k3_0042CD00(x32::Cpu& c) { k3a_0042CD00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
