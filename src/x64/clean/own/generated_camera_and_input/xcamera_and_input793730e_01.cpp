// xcamera_and_input793730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_input793730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xcamera_and_input793730e {
namespace {
// 793730
Vector3f* Vector3f_ScaleToLength(Vector3f* self, Vector3f* vector3f, float x1) {
    const float x_4 = vector3f->field_4;
    const float x_0 = vector3f->field_0;
    const float x_8 = vector3f->field_8;
    const float x = x_4 * x_4 + x_0 * x_0 + x_8 * x_8;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    if (1e-06f > std::fabs(x2)) {
        self->field_0 = 0.0f;
        self->field_4 = 0.0f;
        self->field_8 = 0.0f;
        return self;
    }
    const float x3 = x1 / x2;
    self->field_0 = x_0 * x3;
    self->field_4 = x3 * vector3f->field_4;
    self->field_8 = x3 * vector3f->field_8;
    return self;
}

// 793800
Vector2f* Vector2f_ScaleToLength(Vector2f* self, Vector3f* vector3f, float x1) {
    const float x_4 = vector3f->field_4;
    const float x_0 = vector3f->field_0;
    const float x = x_4 * x_4 + x_0 * x_0;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    if (1e-06f > std::fabs(x2)) {
        self->field_0 = 0.0f;
        self->field_4 = 0.0f;
        return self;
    }
    const float x3 = x1 / x2;
    self->field_0 = x_0 * x3;
    self->field_4 = x3 * vector3f->field_4;
    return self;
}

// 793920
CameraRef* CameraRef_ConstructPoint(CameraRef* self, Observer* entity, Vec3* point) {
    self->callbacks = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->vtable = kTable_CameraRef;
    if (entity && entity->field_5E != 0) entity = nullptr;
    self->entity.address = addressOf(entity);
    self->offset.field_0 = point->x;
    self->offset.field_4 = point->y;
    self->offset.field_8 = point->z;
    self->offset.field_C = 0.0f;
    if (entity) exe::Observer_RegisterPair(entity, self);
    return self;
}

// 7939B0
CameraRef* CameraRef_ConstructRadius(CameraRef* self, Observer* observer, float x2) {
    self->callbacks = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->vtable = kTable_CameraRef;
    if (observer && observer->field_5E != 0) observer = nullptr;
    self->entity.address = addressOf(observer);
    self->offset.field_0 = 0.0f;
    self->offset.field_4 = 0.0f;
    self->offset.field_8 = 0.0f;
    self->offset.field_C = x2;
    if (observer) exe::Observer_RegisterPair(observer, self);
    return self;
}

// 793AC0
Vec3* CameraRef_Resolve(CameraRef* self, Object_6* object, Vec3* to, s32 arg2) {
    auto* entity = self->entity.get();
    Vec3 place{};
    if (!(self->offset.field_C > 0.0f)) {
        if (!entity) {
            to->x = self->offset.field_0;
            to->y = self->offset.field_4;
            to->z = self->offset.field_8;
            return to;
        }
        if (u8(arg2) == 0) {
            if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
            exe::Vector3f_TransformAffinePoint(&self->offset, &place, &entity->field_CC);
        }
        else {
            if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
            const float global_F8758C = g_F8758C;
            struct { Matrix part; u8 rest[36]; } matrix_{};
            Matrix& matrix = matrix_.part;
            std::memcpy(&matrix, &entity->field_CC, 64u);
            matrix.up = global_F8758C;
            matrix.field_14 = g_F87590;
            matrix.field_18 = g_F87594;
            exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
            exe::Vector3f_TransformAffinePoint(&self->offset, &place, &matrix);
        }
        to->x = place.x;
        to->y = place.y;
        to->z = place.z;
        return to;
    }
    Vector3f* vector3f2{};
    if (!entity) {
        vector3f2 = &self->offset;
    }
    else {
        if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
        vector3f2 = &entity->field_FC;
    }
    const float x_0 = vector3f2->field_0;
    const float x_4 = vector3f2->field_4;
    auto* object_6 = g_E188A8.get();
    auto* entityPose_1ED4 = object_6->entityPose_1ED4.get();
    const float x_8 = vector3f2->field_8;
    Vec3* p{};
    if (!entityPose_1ED4) {
        p = pointer<Vec3>(game::exe::var::nowhere);
    }
    else {
        if (entityPose_1ED4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1ED4, object_6);
        p = &entityPose_1ED4->field_FC;
    }
    place.x = p->x - x_0;
    place.y = p->y - x_4;
    place.z = p->z - x_8;
    Vector3f vector3f{};
    auto* normalize = exe::Vector3f_Normalize(&vector3f, &place);
    const float x_C = self->offset.field_C;
    const float x = normalize->y * x_C;
    const float x2 = x_C * normalize->z;
    place.x = normalize->x * x_C + x_0;
    place.y = x + x_4;
    place.z = x2 + x_8;
    to->x = place.x;
    to->y = place.y;
    to->z = place.z;
    return to;
}

// 793CD0
void CameraRef_TransformPoint(CameraRef* self, Object_6* object, Vector3f* vector3f, s32 arg2) {
    auto* entity = self->entity.get();
    if (!entity) {
        self->offset.field_0 = vector3f->field_0;
        self->offset.field_4 = vector3f->field_4;
        self->offset.field_8 = vector3f->field_8;
    }
    else {
        Vec3 place{};
        if (u8(arg2) == 0) {
            if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
            exe::Vector3f_TransformAffinePoint(vector3f, &place, &entity->field_CC);
        }
        else {
            if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
            const float global_F8758C = g_F8758C;
            struct { Matrix part; u8 rest[36]; } matrix_{};
            Matrix& matrix = matrix_.part;
            std::memcpy(&matrix, &entity->field_CC, 64u);
            matrix.up = global_F8758C;
            matrix.field_14 = g_F87590;
            matrix.field_18 = g_F87594;
            exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
            exe::Vector3f_TransformAffinePoint(vector3f, &place, &matrix);
        }
        self->offset.field_0 = place.x;
        self->offset.field_4 = place.y;
        self->offset.field_8 = place.z;
    }
    self->offset.field_C = 0.0f;
}

// 793F10
Vec3* CameraRef_TransformToWorld(CameraRef* self, Object_6* object, Vec3* to, s32 arg2) {
    auto* entity = self->entity.get();
    if (!entity) {
        to->x = self->offset.field_0;
        to->y = self->offset.field_4;
        to->z = self->offset.field_8;
        return to;
    }
    Vec3 place{};
    if (u8(arg2) == 0) {
        if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
        exe::Vector3f_TransformAffinePoint(&self->offset, &place, &entity->field_CC);
    }
    else {
        if (entity->field_C8 == 0) exe::EntityPose_RefreshWorld(entity, object);
        const float global_F8758C = g_F8758C;
        struct { Matrix part; u8 rest[36]; } matrix_{};
        Matrix& matrix = matrix_.part;
        std::memcpy(&matrix, &entity->field_CC, 64u);
        matrix.up = global_F8758C;
        matrix.field_14 = g_F87590;
        matrix.field_18 = g_F87594;
        exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
        exe::Vector3f_TransformAffinePoint(&self->offset, &place, &matrix);
    }
    const float z = place.z;
    const float y = place.y;
    to->x = place.x;
    to->y = y;
    to->z = z;
    return to;
}

// 794070
void CameraPosition_AimAtPoint(CameraPosition* self, float x1, float x2, float x3) {
    Vector3f vector3f{};
    vector3f.field_0 = x1 - self->field_394;
    vector3f.field_4 = x2 - self->field_398;
    vector3f.field_8 = x3 - self->field_39C;
    const float length2 = exe::Vector3f_Length(&vector3f);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    vector3f.field_C = vector3f.field_0 * x;
    vector3f.field_10 = vector3f.field_4 * x;
    vector3f.field_14 = x * vector3f.field_8;
    self->field_3C8 = -float(std::atan2(double(vector3f.field_C), double(vector3f.field_14)));
    self->field_3C4 = exe::Geometry_AsinClamped(vector3f.field_10);
}

// 794360
void MovCam_SeedFromMover(MovCam* self) {
    self->field_394 = self->field_A4;
    self->field_398 = self->field_A8;
    self->field_39C = self->field_AC;
    float local{};
    float local2{};
    u32 local3{};
    exe::Matrix_ExtractNormalizedBasisAngles(&self->field_74, &local, &local2, &local3);
    const float x = -0.0f - local2;
    self->field_3C4 = -0.0f - local;
    self->field_3C8 = x;
}

// 7943D0
void MovCam_IntegratePosition(MovCam* self, float dt) {
    const float x_4 = self->field_3AC.field_4;
    const float x_0 = self->field_3AC.field_0;
    auto* vector3f3 = &self->field_3AC;
    const float x_8 = vector3f3->field_8;
    Vector3f vector3f{};
    vector3f.field_0 = x_4 * x_4 + x_0 * x_0 + x_8 * x_8;
    const float x_02 = vector3f.field_0;
    if (x_02 > 1e-10) {
        vector3f.field_0 = std::sqrt(x_02);
        vector3f.field_0 = vector3f.field_0;
    }
    else {
        vector3f.field_0 = 0.0f;
    }
    auto* child_4D0 = self->field_4D0.get();
    Vector3f vector3f2{};
    if (vector3f.field_0 > child_4D0->field_4C) {
        auto* scaleToLength = exe::Vector3f_ScaleToLength(&vector3f2, vector3f3, child_4D0->field_4C);
        vector3f3->field_0 = scaleToLength->field_0;
        vector3f3->field_4 = scaleToLength->field_4;
        vector3f3->field_8 = scaleToLength->field_8;
    }
    vector3f2.field_0 = vector3f3->field_0 * dt;
    vector3f2.field_4 = vector3f3->field_4 * dt;
    vector3f2.field_8 = dt * vector3f3->field_8;
    self->field_3A0 += vector3f2.field_0;
    self->field_3A4 += vector3f2.field_4;
    self->field_3A8 += vector3f2.field_8;
    vector3f2.field_0 = self->field_3A0 - self->field_3AC.field_C;
    vector3f2.field_4 = self->field_3A4 - self->field_3AC.field_10;
    vector3f2.field_8 = self->field_3A8 - self->field_3AC.field_14;
    const float x_42 = vector3f2.field_4;
    const float x_03 = vector3f2.field_0;
    const float x_82 = vector3f2.field_8;
    vector3f.field_0 = x_42 * x_42 + x_03 * x_03 + x_82 * x_82;
    const float x_04 = vector3f.field_0;
    if (x_04 > 1e-10) {
        vector3f.field_0 = std::sqrt(x_04);
        vector3f.field_0 = vector3f.field_0;
    }
    else {
        vector3f.field_0 = 0.0f;
    }
    if (vector3f.field_0 > child_4D0->field_34) {
        vector3f2.field_0 = self->field_3A0 - self->field_3AC.field_C;
        vector3f2.field_4 = self->field_3A4 - self->field_3AC.field_10;
        vector3f2.field_8 = self->field_3A8 - self->field_3AC.field_14;
        auto* scaleToLength2 = exe::Vector3f_ScaleToLength(&vector3f, &vector3f2, child_4D0->field_34);
        vector3f2.field_0 = scaleToLength2->field_0 + self->field_3AC.field_C;
        vector3f2.field_4 = scaleToLength2->field_4 + self->field_3AC.field_10;
        vector3f2.field_8 = scaleToLength2->field_8 + self->field_3AC.field_14;
        self->field_3A0 = vector3f2.field_0;
        self->field_3A4 = vector3f2.field_4;
        self->field_3A8 = vector3f2.field_8;
    }
    const float x_43 = self->field_3D4.field_4;
    auto* vector3f4 = &self->field_3D4;
    const float x_05 = vector3f4->field_0;
    vector3f.field_0 = x_43 * x_43 + x_05 * x_05;
    const float x_06 = vector3f.field_0;
    if (x_06 > 1e-10) {
        vector3f.field_0 = std::sqrt(x_06);
        vector3f.field_0 = vector3f.field_0;
    }
    else {
        vector3f.field_0 = 0.0f;
    }
    if (vector3f.field_0 > child_4D0->field_50) {
        auto* scaleToLength3 = exe::Vector2f_ScaleToLength(&vector3f, vector3f4, child_4D0->field_50);
        vector3f4->field_0 = scaleToLength3->field_0;
        vector3f4->field_4 = scaleToLength3->field_4;
    }
    vector3f.field_0 = vector3f4->field_0 * dt;
    vector3f.field_4 = dt * vector3f4->field_4;
    self->field_3CC += vector3f.field_0;
    self->field_3D0 += vector3f.field_4;
    vector3f.field_0 = self->field_3CC - self->field_3D4.field_8;
    vector3f.field_4 = self->field_3D0 - self->field_3D4.field_C;
    const float x_44 = vector3f.field_4;
    const float x_07 = vector3f.field_0;
    const float x = x_44 * x_44 + x_07 * x_07;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    if (!(x2 > child_4D0->field_38)) return;
    vector3f.field_0 = self->field_3CC - self->field_3D4.field_8;
    vector3f.field_4 = self->field_3D0 - self->field_3D4.field_C;
    auto* scaleToLength4 = exe::Vector2f_ScaleToLength(&vector3f2, &vector3f, child_4D0->field_38);
    vector3f.field_0 = scaleToLength4->field_0 + self->field_3D4.field_8;
    vector3f.field_4 = scaleToLength4->field_4 + self->field_3D4.field_C;
    self->field_3CC = vector3f.field_0;
    self->field_3D0 = vector3f.field_4;
}

// 794B50
Object_11* MovCam_AimDeltaToTargetDefault(MovCam* self, Object_11* object, s32 arg2) {
    exe::CameraPosition_AimDeltaToTarget(self, object, arg2, self->field_4D0->field_54);
    return object;
}

// 795180
void MovCam_FollowTarget(MovCam* self, float x1) {
    const float x = ((self->field_3EC - 1.0f) * x1 / 0.05f + 1.0f) * self->field_4F8;
    self->field_3D4.field_14 = x;
    if (0.001f > x) {
        exe::CameraPosition_AimAtTargetOffset(self, self->field_3D4.field_10, -1.0f);
        return;
    }
    Object_11 local{};
    exe::CameraPosition_AimDeltaToTarget(self, &local, self->field_3D4.field_10, self->field_4D0->field_54);
    Vector2f vector2f{};
    vector2f.field_0 = -local.field_0;
    vector2f.field_4 = -local.field_4;
    const float x_0 = vector2f.field_0;
    const float x_4 = vector2f.field_4;
    const float x2 = x_0 * x_0 + x_4 * x_4;
    const float x3 = !(x2 > 1e-10) ? 0.0f : std::sqrt(x2);
    const float x_14 = self->field_3D4.field_14;
    if (!(x3 > x_14)) {
        self->field_4F8 = x3;
        self->field_3D4.field_14 = x3;
        return;
    }
    local.field_0 = exe::Vector2f_ReciprocalLength(&vector2f);
    const float x_02 = local.field_0;
    local.field_0 = x_02 * vector2f.field_0;
    local.field_4 = x_02 * vector2f.field_4;
    const float x4 = x3 - x_14;
    vector2f.field_0 = local.field_0 * x4;
    vector2f.field_4 = x4 * local.field_4;
    self->field_3C4 += vector2f.field_0;
    self->field_3C8 = vector2f.field_4 + self->field_3C8;
}

// ---- functions whose arguments come in registers
void enter_793AC0(Cpu& c) { enterPrivate(c, 2, [&] { return CameraRef_Resolve(incoming<CameraRef*>(c.ecx), incoming<Object_6*>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_793CD0(Cpu& c) { enterPrivate(c, 2, [&] { return CameraRef_TransformPoint(incoming<CameraRef*>(c.ecx), incoming<Object_6*>(c.eax), incomingArgument<Vector3f*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_793F10(Cpu& c) { enterPrivate(c, 2, [&] { return CameraRef_TransformToWorld(incoming<CameraRef*>(c.ecx), incoming<Object_6*>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Vector3f_ScaleToLength), "auto_camera_and_input", "Vector3f_ScaleToLength", GAME_REGISTERS(Vector3f_ScaleToLength)},
    {EXE_ROW(fn::other::BSP_Vector2f_ScaleToLength), "auto_camera_and_input", "Vector2f_ScaleToLength", GAME_REGISTERS(Vector2f_ScaleToLength)},
    {EXE_ROW(fn::camera::BSP_CameraRef_ConstructPoint), "auto_camera_and_input", "CameraRef_ConstructPoint", GAME_MEMBER(CameraRef_ConstructPoint)},
    {EXE_ROW(fn::camera::BSP_CameraRef_ConstructRadius), "auto_camera_and_input", "CameraRef_ConstructRadius", GAME_MEMBER(CameraRef_ConstructRadius)},
    {s32(game::exe::fn::camera::BSP_CameraRef_Resolve), "auto_camera_and_input", "CameraRef_Resolve", enter_793AC0},
    {s32(game::exe::fn::camera::BSP_CameraRef_TransformPoint), "auto_camera_and_input", "CameraRef_TransformPoint", enter_793CD0},
    {s32(game::exe::fn::camera::BSP_CameraRef_TransformToWorld), "auto_camera_and_input", "CameraRef_TransformToWorld", enter_793F10},
    {EXE_ROW(fn::camera::BSP_CameraPosition_AimAtPoint), "auto_camera_and_input", "CameraPosition_AimAtPoint", GAME_MEMBER(CameraPosition_AimAtPoint)},
    {EXE_ROW(fn::other::BSP_MovCam_SeedFromMover), "auto_camera_and_input", "MovCam_SeedFromMover", GAME_MEMBER(MovCam_SeedFromMover)},
    {EXE_ROW(fn::other::BSP_MovCam_IntegratePosition), "auto_camera_and_input", "MovCam_IntegratePosition", GAME_MEMBER(MovCam_IntegratePosition)},
    {EXE_ROW(fn::ai::BSP_MovCam_AimDeltaToTargetDefault), "auto_camera_and_input", "MovCam_AimDeltaToTargetDefault", GAME_MEMBER(MovCam_AimDeltaToTargetDefault)},
    {EXE_ROW(fn::ai::BSP_MovCam_FollowTarget), "auto_camera_and_input", "MovCam_FollowTarget", GAME_MEMBER(MovCam_FollowTarget)},
};
extern "C" const x32::Fn k3a_00793920 = GAME_MEMBER(CameraRef_ConstructPoint); extern "C" void k3_00793920(x32::Cpu& c) { k3a_00793920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007939B0 = GAME_MEMBER(CameraRef_ConstructRadius); extern "C" void k3_007939B0(x32::Cpu& c) { k3a_007939B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00794070 = GAME_MEMBER(CameraPosition_AimAtPoint); extern "C" void k3_00794070(x32::Cpu& c) { k3a_00794070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00794360 = GAME_MEMBER(MovCam_SeedFromMover); extern "C" void k3_00794360(x32::Cpu& c) { k3a_00794360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00795180 = GAME_MEMBER(MovCam_FollowTarget); extern "C" void k3_00795180(x32::Cpu& c) { k3a_00795180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00793730 = GAME_REGISTERS(Vector3f_ScaleToLength); extern "C" void k3_00793730(x32::Cpu& c) { k3a_00793730(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00793800 = GAME_REGISTERS(Vector2f_ScaleToLength); extern "C" void k3_00793800(x32::Cpu& c) { k3a_00793800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00793AC0 = &::game::xcamera_and_input793730e::enter_793AC0; extern "C" void k3_00793AC0(x32::Cpu& c) { k3a_00793AC0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00793F10 = &::game::xcamera_and_input793730e::enter_793F10; extern "C" void k3_00793F10(x32::Cpu& c) { k3a_00793F10(c); }   // K3 direct target (batch 6: adapter of this module)
