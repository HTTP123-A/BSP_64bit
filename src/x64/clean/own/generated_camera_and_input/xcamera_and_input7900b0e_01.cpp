// xcamera_and_input7900b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcamera_and_input7900b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xcamera_and_input7900b0e {
namespace {
// 7900B0
MovCamInterpolator* MovCamInterpolator_Init(MovCamInterpolator* self, String* string, float x2, float x3, float x4, float x5) {
    auto* characters = string->characters.get();
    if (characters && exe::stricmp(characters, kText_turnHInput) == 0) {
        self->id0 = 1;
    }
    else if (!exe::NativeString_EqualsCStringInsensitive(string, kText_turnVInput)) {
        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_walkHInput)) {
            if (!exe::NativeString_EqualsCStringInsensitive(string, kText_walkVInput)) {
                if (!exe::NativeString_EqualsCStringInsensitive(string, kText_zoomInput)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(string, kText_moveSpeed)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(string, kText_rotSpeed)) {
                            if (exe::NativeString_EqualsCStringInsensitive(string, kText_zoom)) self->id0 = 8;
                        }
                        else {
                            self->id0 = 7;
                        }
                    }
                    else {
                        self->id0 = 6;
                    }
                }
                else {
                    self->id0 = 5;
                }
            }
            else {
                self->id0 = 4;
            }
        }
        else {
            self->id0 = 3;
        }
    }
    else {
        self->id0 = 2;
    }
    self->field_4 = x2;
    self->field_8 = x3;
    self->field_C = x4;
    self->field_10 = x5;
    self->field_14 = 0.0f;
    return self;
}

// 7901D0
void MovCam_ApplyInterpolators(MovCam* self, MovCam* camera) {
    const float x_14 = self->field_14;
    const float lookTarget390 = self->lookTarget390;
    if (!(lookTarget390 > x_14)) {
        const float pitch = self->pitch;
        const float submode388 = self->submode388;
        const float x = (x_14 - lookTarget390) / self->currentPos394;
        float x2 = submode388 + (pitch - submode388) * x;
        if (x >= 1.0f) x2 = pitch;
        const s32 heading = self->heading;
        if (heading == 1) {
            camera->field_50C = x2;
        }
        else if (heading == 2) {
            camera->field_510 = x2;
        }
        else if (heading == 3) {
            camera->field_504 = x2;
        }
        else if (heading == 4) {
            camera->field_508 = x2;
        }
        else if (heading == 5) {
            camera->field_514 = x2;
        }
        else if (heading == 6) {
            exe::MovCam_SetLinearSpeedLimit(camera->movCam_4D0, x2);
        }
        else if (heading == 7) {
            exe::MovCam_SetAngularSpeedLimit(camera->movCam_4D0, x2);
        }
        else if (heading == 8) exe::MovCam_SetZoom(camera, x2);
    }
}

// 790320
CameraRef* CameraRef_Assign(CameraRef* self, Object_6* src) {
    self->entity.address = src->observer_14.address;
    self->offset = src->field_18;
    self->field_1C = src->field_1C;
    self->field_20 = src->field_20;
    auto* entity = self->entity.get();
    self->field_24 = src->field_24;
    if (entity) exe::Observer_RegisterPair(entity, self);
    return self;
}

// 790360
MovCam* function_790360(MovCam* self, u32 arg1) {
    self->heading = kTable_MovCam;
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 790460
void MovCam_SnapshotTrackedFields(MovCam* self) {
    self->field_370 = self->field_224;
    self->field_374 = self->field_228;
    self->field_378 = self->field_22C;
    self->field_37C = self->field_254;
    self->field_380 = self->field_258;
    self->field_384 = self->field_2F0;
    self->field_388 = self->field_278;
    self->field_38C = self->field_2F8;
}

// 7904D0
void MovCam_WrapAndClampAngles(MovCam* self) {
    auto* math = &self->field_3C4;
    exe::Math_WrapAngleInPlace_Provisional(math);
    exe::Math_WrapAngleInPlace_Provisional(&self->field_3C8);
    const float x_0 = math->field_0;
    if (x_0 > 1.5707964f) {
        math->field_0 = 1.5707964f;
        return;
    }
    if (-1.5707964f > x_0) math->field_0 = -1.5707964f;
}

// 790540
void MovCam_KeepAboveGround(MovCam* self) {
    float local{};
    if (exe::World_GroundHeightAt(self->world_30, &self->field_394, &local)) {
        local += 2.0f;
        const float x_398 = self->field_398;
        if (!(x_398 > local)) {
            self->field_398 = local;
            return;
        }
        self->field_398 = x_398;
    }
}

// 791640
void OrbitInputModifier_TrackTick(OrbitInputModifier* self, u32) {
    float distanceRate1c = self->distanceRate1c;
    if (!(distanceRate1c > 0.0f)) distanceRate1c = -0.0f - distanceRate1c;
    float x = distanceRate1c * 1.4f;
    if (5.0f > x) {
        self->lastTime20 = 5.0f;
        return;
    }
    if (x > 3e+02f) x = 3e+02f;
    self->lastTime20 = x;
}

// 7916C0
// result not known: no caller was found that shows whether it is used. Written as void; the test does not compare it
void OrbitInputModifier_Begin(OrbitInputModifier* self, s32 arg1, u32) {
    auto* yaw8 = self->yaw8.get();
    struct { Matrix part; u8 rest[4]; } matrix_{};
    Matrix& matrix = matrix_.part;
    std::memcpy(&matrix, pointer<void>(arg1 + 1320), 64u);
    auto* entityPose_1C = yaw8->entityPose_1C.get();
    if (entityPose_1C) {
        if (entityPose_1C->clearedOnRefresh == 0) {
            exe::EntityPose_RefreshWorld(entityPose_1C, yaw8);
            entityPose_1C->clearedOnRefresh = 1;
            exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_1C->field_110, &entityPose_1C->world);
        }
        u32 local[16]{};
        exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_Multiply4x4(&matrix, local, &entityPose_1C->field_110));
    }
    auto* yaw82 = self->yaw8.get();
    const float x = matrix.place - yaw82->field_34;
    const float x2 = matrix.field_34 - yaw82->field_38;
    const float x3 = matrix.field_38 - yaw82->field_3C;
    const float x4 = x * x + x2 * x2 + x3 * x3;
    const float x5 = !(x4 > 1e-10) ? 0.0f : std::sqrt(x4);
    self->distanceRate1c = x5;
    if (1e-05 > x5) {
        self->pitchRate14 = 0.0f;
        self->yawRateC = 0.0f;
    }
    else {
        const float x6 = x / x5;
        const float x7 = x2 / x5;
        const float x8 = x3 / x5;
        const float x9 = !(x7 > 1.0f) ? (!(-1.0f > x7) ? std::acos(x7) : 3.1415927f) : 0.0f;
        self->pitchRate14 = x9;
        self->yawRateC = float(std::atan2(double(x6), double(x8)));
    }
    auto* entityPose_1C2 = yaw82->entityPose_1C.get();
    if (entityPose_1C2) {
        auto* child_BC = entityPose_1C2->field_538->field_BC.get();
        if (child_BC) {
            self->field_28 = child_BC->field_4;
            return;
        }
    }
    self->field_28 = 0;
}

// 792500
// to polish: 2 places without a name
float GameCameraModifier_ResolveThetaKey(GameCameraModifier* self, s32 arg1) {
    checked::checkIndexShift<3>(advance(self, 24), arg1);
    const double value = at<float>(self->field_1C, s32(u32(arg1) * 8 + 4));
    if (!(value >= 10000.0)) return float(value);
    const u32 value2 = u32(s64(value - 9999.900390625));
    auto* object = &self->field_58;
    const s32 value_4 = object->field_4;
    if (value_4 != 0) {
        const u32 value3 = (object->field_8 - value_4) / 24;
        if (value2 < value3) {
            auto* result = exe::function_78E9E0(object, value2);
            auto* entityPose_14 = result->entityPose_14.get();
            if (entityPose_14) {
                auto* entityPose_1C = self->camera8->entityPose_1C.get();
                if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, result);
                Object_17 local{};
                exe::Vector3f_TransformAffinePoint(&entityPose_14->field_FC, &local, exe::EntityPose_GetDerivedAffineInverse(entityPose_1C));
                const double value_8 = local.field_8;
                const double value4 = part<float>(local.field_0, 0);
                local.field_0 = part<float>(local.field_0, 4);
                const double value5 = float(-float(std::atan2(local.field_0, float(std::sqrt(float(value_8 * value_8 + value4 * value4))))));
                return float(value5);
            }
        }
    }
    return float(0.0);
}

// 792710
// to polish: 4 places without a name
void GameCameraModifier_WriteBits(GameCameraModifier* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteNumericFloat(bitCursor, self->thetaEntities58, 0, 0, 1.0f, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->rhoLinear14, 0, 0, 1.0f, 8);
    auto* child_1C = self->field_1C.get();
    const s32 value = child_1C ? self->field_20 - s32(addressOf(child_1C)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value, 8);
    u32 value2 = 0u;
    for (;;) {
        auto* child_1C2 = self->field_1C.get();
        if (!child_1C2 || value2 >= u32(self->field_20 - s32(addressOf(child_1C2)) >> 3)) break;
        checked::checkIndexShift<3>(advance(self, 24), value2);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_1C, s32(value2 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 24), value2);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_1C, s32(value2 * 8) + 4), 0, 1, 1e+02f, 18);
        ++value2;
    }
    auto* child_2C = self->field_2C.get();
    const s32 value3 = child_2C ? self->field_30 - s32(addressOf(child_2C)) >> 3 : 0;
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, value3, 8);
    u32 value4 = 0u;
    for (;;) {
        auto* child_2C2 = self->field_2C.get();
        if (!child_2C2 || value4 >= u32(self->field_30 - s32(addressOf(child_2C2)) >> 3)) return;
        checked::checkIndexShift<3>(advance(self, 40), value4);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_2C, s32(value4 * 8)), 0, 1, 256.0f, 18);
        checked::checkIndexShift<3>(advance(self, 40), value4);
        exe::BitCursor_WriteNumericFloat(bitCursor, at<s32>(self->field_2C, s32(value4 * 8) + 4), 0, 1, 1e+02f, 18);
        ++value4;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_MovCamInterpolator_Init_007900b0), "auto_camera_and_input", "MovCamInterpolator_Init", GAME_MEMBER(MovCamInterpolator_Init)},
    {EXE_ROW(fn::other::BSP_MovCam_ApplyInterpolators), "auto_camera_and_input", "MovCam_ApplyInterpolators", GAME_MEMBER(MovCam_ApplyInterpolators)},
    {EXE_ROW(fn::camera::BSP_CameraRef_Assign), "auto_camera_and_input", "CameraRef_Assign", GAME_MEMBER(CameraRef_Assign)},
    {EXE_ROW(fn::camera_and_input::function_790360), "auto_camera_and_input", "function_790360", GAME_MEMBER(function_790360)},
    {EXE_ROW(fn::camera_and_input::MovCam_SnapshotTrackedFields), "auto_camera_and_input", "MovCam_SnapshotTrackedFields", GAME_MEMBER(MovCam_SnapshotTrackedFields)},
    {EXE_ROW(fn::other::BSP_MovCam_WrapAndClampAngles), "auto_camera_and_input", "MovCam_WrapAndClampAngles", GAME_MEMBER(MovCam_WrapAndClampAngles)},
    {EXE_ROW(fn::other::BSP_MovCam_KeepAboveGround), "auto_camera_and_input", "MovCam_KeepAboveGround", GAME_MEMBER(MovCam_KeepAboveGround)},
    {EXE_ROW(fn::camera_and_input::OrbitInputModifier_TrackTick), "auto_camera_and_input", "OrbitInputModifier_TrackTick", GAME_MEMBER(OrbitInputModifier_TrackTick)},
    {EXE_ROW(fn::camera_and_input::OrbitInputModifier_Begin), "auto_camera_and_input", "OrbitInputModifier_Begin", GAME_MEMBER(OrbitInputModifier_Begin)},
    {EXE_ROW(fn::camera::BSP_GameCameraModifier_ResolveThetaKey), "auto_camera_and_input", "GameCameraModifier_ResolveThetaKey", GAME_MEMBER(GameCameraModifier_ResolveThetaKey)},
    {EXE_ROW(fn::camera_and_input::GameCameraModifier_WriteBits), "auto_camera_and_input", "GameCameraModifier_WriteBits", GAME_MEMBER(GameCameraModifier_WriteBits)},
};
extern "C" const x32::Fn k3a_007900B0 = GAME_MEMBER(MovCamInterpolator_Init); extern "C" void k3_007900B0(x32::Cpu& c) { k3a_007900B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00790320 = GAME_MEMBER(CameraRef_Assign); extern "C" void k3_00790320(x32::Cpu& c) { k3a_00790320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007904D0 = GAME_MEMBER(MovCam_WrapAndClampAngles); extern "C" void k3_007904D0(x32::Cpu& c) { k3a_007904D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00790540 = GAME_MEMBER(MovCam_KeepAboveGround); extern "C" void k3_00790540(x32::Cpu& c) { k3a_00790540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00792500 = GAME_MEMBER(GameCameraModifier_ResolveThetaKey); extern "C" void k3_00792500(x32::Cpu& c) { k3a_00792500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
