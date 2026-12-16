// xplanes42cc30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes42cc30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes42cc30e {
namespace {
// 42CC30
void PlaneChaseCamera_Reset(PlaneChaseCamera* self) {
    exe::Entity_InheritRaceAndActivate(self);
    if (self->field_3F8 != 0) return;
    self->field_2B8.field_134 = 0.0f;
    self->field_2B8.field_E4 = 0.0f;
    self->field_2B8.field_E8 = 0.0f;
    self->field_2B8.field_EC = 0.0f;
    self->field_2B8.field_F0 = 0.0f;
    self->field_2B8.field_F8 = 0.0f;
    self->field_2B8.field_FC = 0.0f;
    self->field_2B8.field_100 = 0.0f;
    self->field_2B8.field_104 = 0.0f;
    self->field_2B8.field_108 = 0.0f;
    self->field_2B8.field_138 = 0;
    self->field_2B8.field_118 = 0.0f;
    self->field_2B8.field_110 = 0.0f;
    self->field_2B8.field_114 = 0.0f;
    self->field_2B8.field_10C = 0.0f;
    self->field_2B8.field_124 = 0.0f;
    self->field_2B8.field_11C = 0.0f;
    self->field_2B8.field_128 = 0.0f;
    self->field_2B8.field_120 = 0.0f;
    self->field_2B8.field_130 = 0.0f;
    self->field_2B8.field_12C = 0.0f;
    exe::Matrix_Copy4x4X87(&self->field_2B8, &self->field_74);
}

// 42CD50
void PlaneChaseCamera_CopyStateIfSameTarget(PlaneChaseCamera* self, Object_4* object) {
    if (self->field_2B8.entityPose_D0.get() != object->field_2B8.entityPose_D0.get()) return;
    self->field_3F8 = 10;
    self->field_2B8.field_E0 = object->field_2B8.field_E0;
    auto* object2 = &object->field_2B8;
    self->field_2B8.field_E4 = object2->field_E4;
    auto* matrix = &self->field_2B8;
    matrix->field_E8 = object2->field_E8;
    matrix->field_EC = object2->field_EC;
    matrix->field_F0 = object2->field_F0;
    matrix->field_F4 = object2->field_F4;
    matrix->field_F8 = object2->field_F8;
    matrix->field_FC = object2->field_FC;
    matrix->field_100 = object2->field_100;
    matrix->field_104 = object2->field_104;
    matrix->field_10C = object2->field_10C;
    matrix->field_110 = object2->field_110;
    matrix->field_114 = object2->field_114;
    matrix->field_118 = object2->field_118;
    matrix->field_11C = object2->field_11C;
    matrix->field_120 = object2->field_120;
    matrix->field_124 = object2->field_124;
    matrix->field_128 = object2->field_128;
    matrix->field_12C = object2->field_12C;
    matrix->field_130 = object2->field_130;
    matrix->field_134 = object2->field_134;
    matrix->field_138 = object2->field_138;
    matrix->field_13C = object2->field_13C;
    exe::Matrix_Copy4x4X87(matrix, object2);
}

// 42CEA0
void PlaneChaseCamera_AdoptFrom(PlaneChaseCamera* self, Object_4* result) {
    if (result) {
        if (!callVirtual<bool>(result, 23, {81})) {
            if (!callVirtual<bool>(result, 23, {84})) return;
            result = exe::function_798D70(result);
            if (!result || !callVirtual<bool>(result, 23, {81})) return;
        }
        exe::PlaneChaseCamera_CopyStateIfSameTarget(self, result);
    }
}

// 42DAF0
void RandomWander_Advance(RandomWander* self, float x1) {
    const float x_24 = self->field_24;
    if (!(x_24 > self->field_30)) {
        const float x = x_24 + x1;
        self->field_24 = x;
        if (x >= self->field_28) {
            for (;;) {
                const float x_28 = self->field_28;
                const float x_2C = self->field_2C;
                if (!(x_2C >= x_28)) break;
                const float x2 = self->field_24 - x_28;
                self->field_24 = x_28;
                self->field_2C = x_2C - x_28;
                exe::RandomWander_Evaluate(self);
                exe::RandomWander_Retarget(self);
                self->field_24 = x2;
                if (!(self->field_24 >= self->field_28)) {
                    exe::RandomWander_Evaluate(self);
                    return;
                }
            }
        }
        exe::RandomWander_Evaluate(self);
    }
}

// 42E030
void PlaneCockpitCamera_SetPlane(PlaneCockpitCamera* self, Object_8* object, Vec3* to, Vec3* to2) {
    auto* child_3C0 = self->field_3C0.get();
    if (child_3C0) {
        letGo(child_3C0);
        self->field_3C0.address = 0;
    }
    self->field_3C0.address = addressOf(object);
    hold(object);
    self->field_3C4 = to->x;
    self->field_3C8 = to->y;
    self->field_3CC = to->z;
    self->field_3D0 = to2->x;
    self->field_3D4 = to2->y;
    self->field_3D8 = to2->z;
    callVirtual(self, 55 /* Step */, {0});
}

// 42E180
// to polish: 11 places without a name
void CameraMover_BuildFrustumPlanes(CameraMover* self) {
    if (self->field_1F4 != 0) return;
    auto* object = as<Object_12>(&self->field_200.field_58);
    const float fovAspectProduct = exe::Camera_GetFovAspectProduct(self->camera);
    object->field_8 = -1.0f;
    object->field_0 = 0.0f;
    object->field_4 = 0.0f;
    auto* object2 = &object->field_10;
    at<float>(object2, -4) = self->camera->field_1D4;
    object2->field_0 = 0.0f;
    object2->field_4 = 0.0f;
    object2->field_8 = 1.0f;
    auto* object3 = &object2->field_10;
    at<float>(object3, -4) = 3e+02f / g_E188A8->field_19FC->field_1C4;
    const float x = float(std::sin(double(self->camera->field_1C4 * 0.5f)));
    const float x2 = float(std::cos(double(self->camera->field_1C4 * 0.5f)));
    object3->field_0 = 0.0f;
    object3->field_4 = x2;
    object3->field_C = 0.0f;
    auto* object4 = &object3->field_10;
    const float x3 = -0.0f - x;
    const float x4 = fovAspectProduct * 0.5f;
    at<float>(object4, -8) = x3;
    object4->field_0 = 0.0f;
    object4->field_4 = -0.0f - x2;
    object4->field_8 = x3;
    object4->field_C = 0.0f;
    auto* object5 = &object4->field_10;
    const float x5 = float(std::cos(double(x4)));
    object5->field_0 = x5;
    object5->field_4 = 0.0f;
    object5->field_C = 0.0f;
    auto* object6 = &object5->field_10;
    const float x6 = -0.0f - float(std::sin(double(x4)));
    at<float>(object6, -8) = x6;
    object6->field_0 = -0.0f - x5;
    object6->field_4 = 0.0f;
    object6->field_8 = x6;
    object6->field_C = 0.0f;
    auto* camera = self->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    const float position = camera->position;
    const float x_124 = camera->field_124;
    const float x_128 = camera->field_128;
    auto* object7 = &self->field_200;
    s32 value = 6;
    struct { Vector3f part; u8 rest[8]; } vector3f_{};
    Vector3f& vector3f = vector3f_.part;
    for (;;) {
        auto* camera2 = self->camera.get();
        if (!(camera2->flags & 2)) exe::Transform_RefreshWorldMatrix(camera2);
        auto* result = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f, &object7->field_58, &camera2->world, 0);
        at<float>(object7, -8) = result->x;
        object7 = advance(object7, 16);
        const s32 value2 = value - 1;
        at<float>(object7, -20) = result->y;
        at<float>(object7, -16) = result->z;
        const float x7 = at<float>(object7, -24) * position + at<float>(object7, -20) * x_124 + x_128 * at<float>(object7, -16);
        at<float>(object7, -12) = x7 + object7->field_54;
        if (value == 1) {
            self->field_1F4 = 1;
            return;
        }
        value = value2;
    }
}

// 42F760
s32 PlaneCockpitCamera_Reset(PlaneCockpitCamera* self) {
    exe::Entity_InheritRaceAndActivate(self);
    const s32 singleton = exe::GameTuning_GetSingleton(self);
    Object_21 local{};
    std::memcpy(&local, pointer<void>(singleton + 132), 52u);
    float x_4 = local.field_4;
    if (0.1f > local.field_4) x_4 = 0.1f;
    const float x_30 = local.field_30;
    self->field_390 = x_4;
    self->field_3A4 = x_4;
    self->field_3B8 = x_4;
    const float x_2C = local.field_2C;
    self->field_45C = x_2C;
    self->field_460 = x_2C;
    const float x_302 = local.field_30;
    self->field_468 = x_302;
    self->field_46C = x_302;
    self->field_458 = x_30 + 0.2f;
    return singleton;
}

// 431480
// to polish: block left with break, long
void PlaneChaseCamera_UpdateChase(PlaneChaseCamera* self, float x1) {
    auto* matrix3 = &self->field_2B8;
    Geometry geometry{};
    Geometry geometry2{};
    Geometry geometry3{};
    Object_23 local{};
    Matrix matrix{};
    Matrix matrix2{};
    u32 local2[16]{};
    float x{};
    float x_34{};
    float x_0{};
    float x2{};
    float x_02{};
    EntityPose* entityPose_D0{};
    float x_4{};
    float x_8{};
    float x3{};
    float x_28{};
    float x_82{};
    float x4{};
    float x5{};
    float up{};
    float x_13C{};
    float x6{};
    float x7{};
    Object_2* updateOffsets{};
    float x_03{};
    EntityPose* entityPose_D02{};
    Object_2* object{};
    Object_2* object2{};
    float x_18{};
    Object_2* copy4x4X87{};
    float x8{};
    float x9{};
    Object_24* child_538{};
    float x_13C2{};
    float x10{};
    float x11{};
    float x_FC{};
    EntityPose* entityPose_D03{};
    float x_42{};
    float x12{};
    float result{};
    s32 worldValid{};
    EntityPose* entityPose_D04{};
    float x13{};
    s32 worldValid2{};
    float x14{};
    float x_83{};
    float x_04{};
    float x_84{};
    while (x1 >= 0.0f) {
        const float x15 = !(x1 >= 0.01f) ? x1 : 0.01f;
        do {
            if (self->field_2B8.entityPose_D0) {
                updateOffsets = exe::PlaneChaseCamera_UpdateOffsets(self, x15);
                entityPose_D02 = self->field_2B8.entityPose_D0.get();
                if (entityPose_D02 && entityPose_D02->field_5D == 0 && entityPose_D02->field_911 == 0) {
                    if (entityPose_D02->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_D02, updateOffsets);
                    exe::Matrix_Copy4x4X87(matrix3, &entityPose_D02->world);
                    child_538 = self->field_2B8.entityPose_D0->field_538.get();
                    x13 = child_538->field_168 / self->field_2B8.field_CC;
                    geometry3.field_48 = child_538->field_16C;
                    exe::Matrix_PremultiplyYawThenPitch(matrix3, self->field_2B8.field_118, self->field_2B8.field_114);
                    local.field_0 = -0.0f - self->field_2B8.field_F8;
                    exe::Matrix_Copy4x4X87(&matrix, exe::Matrix_BuildRotationZ(&matrix2, &local));
                    copy4x4X87 = exe::Matrix_Copy4x4X87(matrix3, exe::Matrix_Multiply4x4(&matrix, local2, matrix3));
                    entityPose_D04 = self->field_2B8.entityPose_D0.get();
                    worldValid2 = entityPose_D04->worldValid;
                    x = self->field_2B8.field_104 + x13;
                    geometry3.field_70 = self->field_2B8.forward * x;
                    geometry3.field_74 = self->field_2B8.field_24 * x;
                    geometry3.field_78 = x * self->field_2B8.field_28;
                    if (worldValid2 == 0) exe::EntityPose_RefreshWorld(entityPose_D04, copy4x4X87);
                    object2 = &entityPose_D04->world;
                    entityPose_D03 = self->field_2B8.entityPose_D0.get();
                    worldValid = entityPose_D03->worldValid;
                    x14 = self->field_2B8.field_100 + geometry3.field_48;
                    geometry3.field_58 = x14 * object2->field_10;
                    geometry3.field_5C = object2->field_14 * x14;
                    geometry3.field_60 = x14 * object2->field_18;
                    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_D03, object2);
                    object = &entityPose_D03->world;
                    x_FC = self->field_2B8.field_FC;
                    geometry3.field_C8 = object->field_0 * x_FC;
                    geometry3.field_CC = object->field_4 * x_FC;
                    geometry3.field_D0 = x_FC * object->field_8;
                    geometry3.field_110 = geometry3.field_C8 + geometry3.field_58;
                    geometry3.field_114 = geometry3.field_CC + geometry3.field_5C;
                    geometry3.field_118 = geometry3.field_D0 + geometry3.field_60;
                    geometry3.field_E0 = geometry3.field_110 - geometry3.field_70;
                    geometry3.field_E4 = geometry3.field_114 - geometry3.field_74;
                    geometry3.field_E8 = geometry3.field_118 - geometry3.field_78;
                    self->field_2B8.place += geometry3.field_E0;
                    self->field_2B8.field_34 = geometry3.field_E4 + self->field_2B8.field_34;
                    self->field_2B8.field_38 = geometry3.field_E8 + self->field_2B8.field_38;
                    exe::Matrix_PremultiplyYawThenPitch(matrix3, self->field_2B8.field_128, self->field_2B8.field_124);
                    break;
                }
            }
            self->field_2B8.field_130 = 0.0f;
            self->field_2B8.field_12C = 0.0f;
            geometry.field_0 = self->field_2B8.field_D4 - self->field_2B8.place;
            geometry.field_4 = self->field_2B8.field_D8 - self->field_2B8.field_34;
            geometry.field_8 = self->field_2B8.field_DC - self->field_2B8.field_38;
            x_0 = geometry.field_0;
            x_4 = geometry.field_4;
            x_82 = geometry.field_8;
            exe::Geometry_NormalizeVectorWithFloor(&geometry);
            x12 = x_0 * x_0 + x_4 * x_4 + x_82 * x_82;
            x_83 = geometry.field_8;
            x_42 = geometry.field_4;
            x_03 = geometry.field_0;
            if (4e+02f > x12) {
                x_03 = geometry.field_0;
                x5 = std::sqrt(x12) - 2e+01f;
                geometry3.field_24 = x_03 * x5;
                x_42 = geometry.field_4;
                geometry3.field_28 = x_42 * x5;
                x_83 = geometry.field_8;
                geometry3.field_2C = x5 * x_83;
                self->field_2B8.place += geometry3.field_24;
                self->field_2B8.field_34 += geometry3.field_28;
                self->field_2B8.field_38 = geometry3.field_2C + self->field_2B8.field_38;
            }
            x_28 = self->field_2B8.field_28;
            geometry3.field_18 = self->field_2B8.forward;
            geometry3.field_20 = x_28;
            up = self->field_2B8.up;
            geometry3.field_1C = self->field_2B8.field_24;
            geometry3.field_C = up;
            x_18 = geometry3.field_18;
            geometry3.field_10 = self->field_2B8.field_14;
            geometry3.field_14 = self->field_2B8.field_18;
            local.field_4 = x_03 - x_18;
            local.field_8 = x_42 - geometry3.field_1C;
            local.field_C = x_83 - geometry3.field_20;
            x4 = 4.25f * x15;
            geometry3.field_98 = local.field_4 * x4;
            geometry3.field_9C = local.field_8 * x4;
            geometry3.field_A0 = x4 * local.field_C;
            geometry3.field_EC = x_18 + geometry3.field_98;
            geometry3.field_F0 = geometry3.field_9C + geometry3.field_1C;
            geometry3.field_F4 = geometry3.field_A0 + geometry3.field_20;
            geometry3.field_F8 = 0.0f - geometry3.field_C;
            geometry3.field_FC = 1.0f - geometry3.field_10;
            geometry3.field_100 = 0.0f - geometry3.field_14;
            x8 = x15 * 1.5f;
            geometry3.field_B0 = geometry3.field_F8 * x8;
            geometry3.field_B4 = geometry3.field_FC * x8;
            geometry3.field_B8 = x8 * geometry3.field_100;
            geometry3.field_104 = geometry3.field_B0 + geometry3.field_C;
            entityPose_D0 = self->field_2B8.entityPose_D0.get();
            geometry3.field_108 = geometry3.field_B4 + geometry3.field_10;
            geometry3.field_10C = geometry3.field_B8 + geometry3.field_14;
            if (entityPose_D0 && entityPose_D0->field_911 == 0) {
                geometry3.field_30 = x_03 * x15;
                geometry3.field_34 = x_42 * x15;
                geometry3.field_38 = x15 * x_83;
                result = callVirtualFloat(entityPose_D0, 14);
                geometry3.field_3C = geometry3.field_30 * result;
                geometry3.field_40 = geometry3.field_34 * result;
                geometry3.field_44 = result * geometry3.field_38;
                x_13C = self->field_2B8.field_13C;
                geometry3.field_4C = geometry3.field_3C * x_13C;
                geometry3.field_50 = geometry3.field_40 * x_13C;
                geometry3.field_54 = x_13C * geometry3.field_44;
                self->field_2B8.place += geometry3.field_4C;
                self->field_2B8.field_34 = geometry3.field_50 + self->field_2B8.field_34;
                self->field_2B8.field_38 += geometry3.field_54;
                x_13C2 = self->field_2B8.field_13C;
                geometry.field_C = x_13C2 - 0.25f;
                geometry.field_C = floatOf(bitsOf(geometry.field_C) & 0x7FFFFFFFu);
                x2 = x15 * 0.1f;
                if (x2 > geometry.field_C) {
                    self->field_2B8.field_13C = 0.25f;
                }
                else {
                    x7 = !(0.25f > x_13C2) ? x_13C2 - x2 : x_13C2 + x2;
                    self->field_2B8.field_13C = x7;
                }
                x10 = self->field_2B8.field_D4 - self->field_2B8.place;
                geometry2.field_4 = 0.0f;
                geometry2.field_0 = x10;
                geometry2.field_8 = self->field_2B8.field_DC - self->field_2B8.field_38;
                x_04 = geometry2.field_0;
                x_84 = geometry2.field_8;
                exe::Geometry_NormalizeVectorWithFloor(&geometry2);
                x6 = x_04 * x_04 + 0.0f * 0.0f + x_84 * x_84;
                if (3.6e+03f > x6) {
                    geometry3.field_64 = geometry2.field_0 * x15;
                    geometry3.field_68 = geometry2.field_4 * x15;
                    geometry3.field_6C = x15 * geometry2.field_8;
                    x3 = std::sqrt(x6) - 6e+01f;
                    geometry3.field_7C = geometry3.field_64 * x3;
                    geometry3.field_80 = geometry3.field_68 * x3;
                    geometry3.field_84 = x3 * geometry3.field_6C;
                    self->field_2B8.place = geometry3.field_7C + self->field_2B8.place;
                    self->field_2B8.field_34 = geometry3.field_80 + self->field_2B8.field_34;
                    self->field_2B8.field_38 = geometry3.field_84 + self->field_2B8.field_38;
                }
            }
            else {
                geometry3.field_4 = 0.0f;
                geometry3.field_8C = matrix3->row * 5.0f;
                geometry3.field_90 = matrix3->field_4 * 5.0f;
                geometry3.field_94 = 5.0f * matrix3->field_8;
                geometry3.field_A4 = geometry3.field_8C * x15;
                geometry3.field_A8 = geometry3.field_90 * x15;
                geometry3.field_AC = x15 * geometry3.field_94;
                self->field_2B8.place = geometry3.field_A4 + self->field_2B8.place;
                self->field_2B8.field_34 += geometry3.field_A8;
                self->field_2B8.field_38 = geometry3.field_AC + self->field_2B8.field_38;
                geometry3.field_0 = self->field_2B8.field_D4 - self->field_2B8.place;
                geometry3.field_8 = self->field_2B8.field_DC - self->field_2B8.field_38;
                x_02 = geometry3.field_0;
                x_8 = geometry3.field_8;
                exe::Geometry_NormalizeVectorWithFloor(&geometry3);
                x11 = 0.0f * 0.0f + x_02 * x_02 + x_8 * x_8;
                if (1e+04f > x11) {
                    geometry3.field_BC = geometry3.field_0 * x15;
                    geometry3.field_C0 = geometry3.field_4 * x15;
                    geometry3.field_C4 = x15 * geometry3.field_8;
                    x9 = std::sqrt(x11) - 1e+02f;
                    geometry3.field_D4 = geometry3.field_BC * x9;
                    geometry3.field_D8 = geometry3.field_C0 * x9;
                    geometry3.field_DC = x9 * geometry3.field_C4;
                    self->field_2B8.place += geometry3.field_D4;
                    self->field_2B8.field_34 = geometry3.field_D8 + self->field_2B8.field_34;
                    self->field_2B8.field_38 += geometry3.field_DC;
                }
            }
            x_34 = self->field_2B8.field_34;
            geometry3.field_88 = x_34;
            if (45.0f > x_34) self->field_2B8.field_34 = (45.0f - geometry3.field_88) * x15 + self->field_2B8.field_34;
            matrix3->forward = geometry3.field_EC;
            matrix3->field_24 = geometry3.field_F0;
            matrix3->field_28 = geometry3.field_F4;
            matrix3->up = geometry3.field_104;
            matrix3->field_14 = geometry3.field_108;
            matrix3->field_18 = geometry3.field_10C;
        } while (false);
        exe::Matrix_OrthonormalizeBasisRows(matrix3);
        x1 -= 0.01f;
    }
}

// 43A290
bool Camera_PickWorldPointOnHorizontalPlane(Camera* self, Vec3* to, float x1, float x2, float x3, Vec3* to2) {
    Vec3 place{};
    if (exe::Camera_UnprojectScreenRay(self, &place, x1, x2, to2)) {
        const float x = place.x;
        const float x4 = to2->x - x;
        to2->x = x4;
        const float y = place.y;
        const float x5 = to2->y - y;
        to2->y = x5;
        const float z = place.z;
        const float x6 = to2->z - z;
        to2->z = x6;
        if (x5 != 0.0f) {
            const float x7 = (x3 - y) / x5;
            if (!(0.0f > x7)) {
                place.x = x + x4 * x7;
                place.y = y + x5 * x7;
                place.z = z + x7 * x6;
                to->x = place.x;
                to->y = place.y;
                to->z = place.z;
                return true;
            }
        }
    }
    return false;
}

// 43AB50
ScopedByteOverride* ScopedByteOverride_F8D394_Construct(ScopedByteOverride* self, s32 flag) {
    self->field_0 = kTable_ScopedByteOverride;
    self->field_4 = g_F8D394->field_10;
    g_F8D394->field_10 = u8(flag);
    return self;
}

// 43AB80
void ScopedByteOverride_F8D394_Destruct(ScopedByteOverride* self) {
    self->field_0 = kTable_ScopedByteOverride;
    g_F8D394->field_10 = self->field_4;
}

// 48CD50
s32 function_48CD50(Object_27* self) {
    u32 local[2]{};
    return exe::function_4887A0(self, local, self, *self->field_4.get());
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::PlaneChaseCamera_Reset), "auto_planes", "PlaneChaseCamera_Reset", GAME_MEMBER(PlaneChaseCamera_Reset)},
    {EXE_ROW(fn::planes::BSP_PlaneChaseCamera_CopyStateIfSameTarget), "auto_planes", "PlaneChaseCamera_CopyStateIfSameTarget", GAME_MEMBER(PlaneChaseCamera_CopyStateIfSameTarget)},
    {EXE_ROW(fn::planes::PlaneChaseCamera_AdoptFrom), "auto_planes", "PlaneChaseCamera_AdoptFrom", GAME_MEMBER(PlaneChaseCamera_AdoptFrom)},
    {EXE_ROW(fn::planes::RandomWander_Advance), "auto_planes", "RandomWander_Advance", GAME_MEMBER(RandomWander_Advance)},
    {EXE_ROW(fn::planes::BSP_PlaneCockpitCamera_SetPlane), "auto_planes", "PlaneCockpitCamera_SetPlane", GAME_MEMBER(PlaneCockpitCamera_SetPlane)},
    {EXE_ROW(fn::planes::BSP_CameraMover_BuildFrustumPlanes), "auto_planes", "CameraMover_BuildFrustumPlanes", GAME_MEMBER(CameraMover_BuildFrustumPlanes)},
    {EXE_ROW(fn::planes::PlaneCockpitCamera_Reset), "auto_planes", "PlaneCockpitCamera_Reset", GAME_MEMBER(PlaneCockpitCamera_Reset)},
    {EXE_ROW(fn::planes::PlaneChaseCamera_UpdateChase), "auto_planes", "PlaneChaseCamera_UpdateChase", GAME_MEMBER(PlaneChaseCamera_UpdateChase)},
    {EXE_ROW(fn::planes::Camera_PickWorldPointOnHorizontalPlane), "auto_planes", "Camera_PickWorldPointOnHorizontalPlane", GAME_REGISTERS(Camera_PickWorldPointOnHorizontalPlane)},
    {EXE_ROW(fn::other::BSP_ScopedByteOverride_F8D394_Construct), "auto_planes", "ScopedByteOverride_F8D394_Construct", GAME_MEMBER(ScopedByteOverride_F8D394_Construct)},
    {EXE_ROW(fn::other::BSP_ScopedByteOverride_F8D394_Destruct), "auto_planes", "ScopedByteOverride_F8D394_Destruct", GAME_MEMBER(ScopedByteOverride_F8D394_Destruct)},
    {EXE_ROW(fn::planes::function_48CD50), "auto_planes", "function_48CD50", GAME_MEMBER(function_48CD50)},
};
extern "C" const x32::Fn k3a_0042CD50 = GAME_MEMBER(PlaneChaseCamera_CopyStateIfSameTarget); extern "C" void k3_0042CD50(x32::Cpu& c) { k3a_0042CD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042E030 = GAME_MEMBER(PlaneCockpitCamera_SetPlane); extern "C" void k3_0042E030(x32::Cpu& c) { k3a_0042E030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042E180 = GAME_MEMBER(CameraMover_BuildFrustumPlanes); extern "C" void k3_0042E180(x32::Cpu& c) { k3a_0042E180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043AB50 = GAME_MEMBER(ScopedByteOverride_F8D394_Construct); extern "C" void k3_0043AB50(x32::Cpu& c) { k3a_0043AB50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043AB80 = GAME_MEMBER(ScopedByteOverride_F8D394_Destruct); extern "C" void k3_0043AB80(x32::Cpu& c) { k3a_0043AB80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
