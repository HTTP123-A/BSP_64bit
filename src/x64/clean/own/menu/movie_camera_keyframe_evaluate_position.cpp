// by hand: fix_menu, 15.12.2026; the judge: proven
#include "movie_camera_keyframe_evaluate_position_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_movie_camera_keyframe_evaluate_position {
namespace {
// 795650
// to polish: block left with break, long
void MovieCameraKeyframe_EvaluatePosition(MovieCameraKeyframe* self) {
    Object_3 local{};
    if (self->field_24 != 0 && self->field_25 == 0) {
        auto* entityPose_1C = self->entityPose_1C.get();
        if (!entityPose_1C) return;
        struct { Vector3 part; u8 rest[8]; } vector3_{};
        Vector3& vector3 = vector3_.part;
        u32 value{};
        do {
            const s32 value_26 = self->field_26;
            local.field_4 = g_F87574;
            local.field_8 = g_F87578;
            local.field_C = g_F8757C;
            if (value_26 != 0) {
                if (callVirtual<bool>(entityPose_1C, 23, {8})) {
                    self->field_26 = 0;
                    value = 0u;
                    break;
                }
                if (callVirtual<bool>(entityPose_1C, 23, {6})) {
                    auto* child_538 = entityPose_1C->field_538.get();
                    auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(entityPose_1C);
                    local.field_8 = worldPositionRefreshed->field_4 - child_538->field_A8 * 0.5f;
                    value = 65536u;
                    break;
                }
                if (callVirtual<bool>(entityPose_1C, 23, {15})) {
                    auto* position = exe::MovieCameraKeyframe_GetPosition(entityPose_1C, &vector3);
                    local.field_4 = position->x;
                    local.field_8 = position->y;
                    local.field_C = position->z;
                    value = (1u << 24);
                    break;
                }
            }
            value = 0u;
        } while (false);
        auto* entityPose_1C2 = self->entityPose_1C.get();
        if (entityPose_1C2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1C2);
        const s32 value_E8 = self->field_E8;
        struct { Matrix part; u8 rest[4]; } matrix_{};
        Matrix& matrix = matrix_.part;
        std::memcpy(&matrix, &entityPose_1C2->world, 64u);
        Vector3f vector3f{};
        if (value_E8 != 0) {
            auto* idDa = self->idDa.get();
            if (idDa) {
                exe::Vector3f_SubtractTo(idDa->field_74 + 900, &vector3, &matrix.place);
                if (exe::Vector3_LengthFloatThreshold(&vector3) > 0.1f) {
                    auto* normalize = exe::Vector3f_Normalize(&vector3f, &vector3);
                    const float y = normalize->y;
                    const float z = normalize->z;
                    matrix.forward = normalize->x;
                    matrix.field_24 = y;
                    matrix.field_28 = z;
                    exe::Matrix_OrthonormalizeBasisRows(&matrix);
                }
            }
        }
        do {
            if (callVirtual<bool>(self->entityPose_1C.get(), 23, {32})) {
                auto* entityPose_1C3 = self->entityPose_1C.get();
                auto* transform_3CC = entityPose_1C3->transform_3CC.get();
                if (!transform_3CC) {
                    transform_3CC = entityPose_1C3->transform_3C8.get();
                    if (!transform_3CC) break;
                }
                if (!(transform_3CC->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_3CC);
                exe::Matrix_Copy4x4X87(&matrix, &transform_3CC->world);
            }
        } while (false);
        const s32 value_2C = self->field_2C;
        bool leave = false;
        Vector3f vector3f2{};
        Vector3f vector3f4{};
        u32 local2[3]{};
        struct { Vector3 part; u8 rest[8]; } vector33_{};
        Vector3& vector33 = vector33_.part;
        Vector3f vector3f5{};
        float x_8{};
        switch (value_2C) {
        case 0: {
            auto* addTo = exe::Vector3f_AddTo(&matrix.place, local2, &self->field_40);
            self->field_4C.field_0 = addTo->x;
            self->field_4C.field_4 = addTo->y;
            self->field_4C.field_8 = addTo->z;
            self->field_70 = self->field_64.field_0;
            self->field_74 = self->field_64.field_4;
            x_8 = self->field_64.field_8;
            self->field_78 = x_8;
            leave = true;
            break;
        }
        case 1:
            break;
        case 2: {
            if (u8(value >> 16) == 0) {
                matrix.up = g_F8758C;
                matrix.field_14 = g_F87590;
                matrix.field_18 = g_F87594;
                exe::Matrix_OrthonormalizeBasisRows(&matrix);
                auto* vector3f6 = &self->field_40;
                auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(vector3f6, &vector3f5, &matrix);
                self->field_4C.field_0 = transformAffinePoint->x;
                auto* vector3f7 = &self->field_4C;
                vector3f7->field_4 = transformAffinePoint->y;
                vector3f7->field_8 = transformAffinePoint->z;
                if (self->field_30 == 0) {
                    matrix.place.field_0 = g_F87574;
                    matrix.place.field_4 = g_F87578;
                    matrix.place.field_8 = g_F8757C;
                    auto* transformAffinePoint2 = exe::Vector3f_TransformAffinePoint(&self->field_64, &vector3f4, &matrix);
                    self->field_70 = transformAffinePoint2->x;
                    self->field_74 = transformAffinePoint2->y;
                    x_8 = transformAffinePoint2->z;
                    self->field_78 = x_8;
                    leave = true;
                    break;
                }
                auto* subtractTo = exe::Vector3f_SubtractTo(vector3f7, &vector33, &matrix.place);
                self->field_34 = subtractTo->x;
                self->field_38 = subtractTo->y;
                self->field_3C = subtractTo->z;
                vector3f6->field_0 = self->field_34;
                vector3f6->field_4 = self->field_38;
                vector3f6->field_8 = self->field_3C;
                self->field_70 = self->field_64.field_0;
                self->field_74 = self->field_64.field_4;
                self->field_78 = self->field_64.field_8;
                self->field_2C = 0;
                self->field_30 = 0;
                leave = true;
                break;
            }
            break;
        }
        case 3: {
            auto* vector3f8 = &self->field_40;
            auto* transformAffinePoint3 = exe::Vector3f_TransformAffinePoint(vector3f8, &vector3f, &matrix);
            self->field_4C.field_0 = transformAffinePoint3->x;
            auto* vector3f9 = &self->field_4C;
            vector3f9->field_4 = transformAffinePoint3->y;
            vector3f9->field_8 = transformAffinePoint3->z;
            if (self->field_30 == 0) {
                matrix.place.field_0 = g_F87574;
                matrix.place.field_4 = g_F87578;
                matrix.place.field_8 = g_F8757C;
                auto* transformAffinePoint4 = exe::Vector3f_TransformAffinePoint(&self->field_64, &vector3f2, &matrix);
                self->field_70 = transformAffinePoint4->x;
                self->field_74 = transformAffinePoint4->y;
                x_8 = transformAffinePoint4->z;
                self->field_78 = x_8;
                leave = true;
                break;
            }
            auto* subtractTo2 = exe::Vector3f_SubtractTo(vector3f9, &vector3, &matrix.place);
            self->field_34 = subtractTo2->x;
            self->field_38 = subtractTo2->y;
            self->field_3C = subtractTo2->z;
            vector3f8->field_0 = self->field_34;
            vector3f8->field_4 = self->field_38;
            vector3f8->field_8 = self->field_3C;
            self->field_70 = self->field_64.field_0;
            self->field_74 = self->field_64.field_4;
            self->field_78 = self->field_64.field_8;
            self->field_2C = 0;
            self->field_30 = 0;
            leave = true;
            break;
        }
        default: {
            leave = true;
            break;
        }
        }
        if (!leave) {
            matrix.up = g_F8758C;
            matrix.field_14 = g_F87590;
            matrix.field_18 = g_F87594;
            exe::Matrix_OrthonormalizeFromRowYThenZ(&matrix);
            auto* vector3f10 = &self->field_40;
            Vector3f vector3f3{};
            auto* transformAffinePoint5 = exe::Vector3f_TransformAffinePoint(vector3f10, &vector3f3, &matrix);
            self->field_4C.field_0 = transformAffinePoint5->x;
            auto* vector3f11 = &self->field_4C;
            vector3f11->field_4 = transformAffinePoint5->y;
            vector3f11->field_8 = transformAffinePoint5->z;
            self->field_70 = self->field_64.field_0;
            self->field_74 = self->field_64.field_4;
            self->field_78 = self->field_64.field_8;
            if (self->field_30 != 0) {
                struct { Vector3 part; u8 rest[8]; } vector32_{};
                Vector3& vector32 = vector32_.part;
                auto* subtractTo3 = exe::Vector3f_SubtractTo(vector3f11, &vector32, &matrix.place);
                self->field_34 = subtractTo3->x;
                self->field_38 = subtractTo3->y;
                self->field_3C = subtractTo3->z;
                vector3f10->field_0 = self->field_34;
                vector3f10->field_4 = self->field_38;
                vector3f10->field_8 = self->field_3C;
                self->field_2C = 0;
                self->field_30 = 0;
            }
        }
        if (value >> 24 != 0u || u8(value >> 16) != 0) {
            self->field_4C.field_0 -= local.field_4;
            self->field_4C.field_4 -= local.field_8;
            self->field_4C.field_8 -= local.field_C;
        }
    }
    else {
        self->field_4C.field_0 = self->field_40.field_0;
        self->field_4C.field_4 = self->field_40.field_4;
        self->field_4C.field_8 = self->field_40.field_8;
        self->field_70 = self->field_64.field_0;
        self->field_74 = self->field_64.field_4;
        self->field_78 = self->field_64.field_8;
    }
    if (self->field_D9 != 0 && exe::World_GroundHeightAt(g_E188A8->world_19CC, &self->field_4C, &local)) {
        local.field_0 += 1.0f;
        local.field_10 = self->field_4C.field_4;
        if (!(local.field_10 > local.field_0)) {
            self->field_4C.field_4 = local.field_0;
            return;
        }
        self->field_4C.field_4 = local.field_10;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::moveKey), "menu_movie_camera_keyframe_evaluate_position", "MovieCameraKeyframe_EvaluatePosition", GAME_MEMBER(MovieCameraKeyframe_EvaluatePosition)},
};
extern "C" const x32::Fn k3a_00795650 = GAME_MEMBER(MovieCameraKeyframe_EvaluatePosition); extern "C" void k3_00795650(x32::Cpu& c) { k3a_00795650(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
