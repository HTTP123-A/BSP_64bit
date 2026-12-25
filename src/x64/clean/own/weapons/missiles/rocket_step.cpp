// rocket_step.cpp - the air step of a rocket (motor, homing of plane rockets, proximity fuze against planes), as autocpp/gen.py wrote it
// from the machine code (lanec_scene, proven), moved here by hand so that a Missile shot asks for its guidance after it (missile_flight.cpp, on the fixed step thread).
#include "../../lanec_scene/xscene7f84e0_calls.h"
#include "../../auto/plain_support.h"
#include "../../exe/addresses.h"
#include "missile_flight.h"
#include "missile_look_game.h"

namespace game::xscene7f84e0 {
namespace {
// 80A000 Rocket_AirStep (moved from lanec_scene/xscene7f84e0_01.cpp, 17/12: the guidance of Missile shots follows it)
// to polish: 66 places without a name, long
void Rocket_AirStep(Rocket* self, float x1) {
    Object_23 local2{};
    if (at<u8>(&self->field_CC, 968) == 0) {
        local2.field_0 = at<float>(pointer<u8>(at<s32>(&self->field_CC, 584)), 224) - at<float>(&self->field_CC, 964);
        const float x = local2.field_0 > x1 ? x1 : local2.field_0;
        local2.field_18 = x;
        local2.field_0 = x1 - local2.field_18;
        local2.field_C = at<float>(&self->field_CC, 964);
        const float x2 = !(local2.field_C > local2.field_0) ? local2.field_C : local2.field_0;
        local2.field_C = x2;
        if (x2 != 0.0f || x == 0.0f) {
            const s32 value = at<s32>(pointer<u8>(at<s32>(&self->field_CC, 580)), 60);
            at<u8>(&self->field_CC, 968) = 1;
            call(u32(value), advance(&self->field_CC, 580));
        }
    }
    else {
        local2.field_0 = at<float>(&self->field_CC, 964);
        local2.field_18 = 0.0f;
        if (local2.field_0 > x1) {
            local2.field_C = x1;
        }
        else {
            local2.field_C = local2.field_0;
        }
    }
    const float x_18 = local2.field_18;
    float local{};
    local = x_18 + at<float>(&self->field_CC, 964);
    const float x_C = local2.field_C;
    at<float>(&self->field_CC, 964) = local - x_C;
    at<float>(&self->field_CC, 592) -= x_18 * 9.81f;
    at<float>(&self->field_CC, 592) = at<float>(&self->field_CC, 592) - 9.81f * -x_C;
    Vector3f vector3f{};
    struct { Vector3f part; u8 rest[64]; } vector3f2_{};
    Vector3f& vector3f2 = vector3f2_.part;
    if (at<u8>(&self->field_CC, 968) != 0) {
        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, 0);
        Object_27* object = pointer<Object_27>(at<s32>(&self->field_CC, 584));
        auto* object2 = &self->field_CC;
        const float x3 = object2->field_28 * at<float>(&self->field_CC, 596);
        const float x4 = object2->field_24 * at<float>(&self->field_CC, 592) + object2->field_20 * at<float>(&self->field_CC, 588) + x3;
        local2.field_18 = x4;
        local2.field_0 = object->field_D8;
        float x_182 = local2.field_18;
        const float x_0 = local2.field_0;
        if (x_0 > x_182) {
            local2.field_C = object->field_DC * x1 + x_182;
            if (local2.field_C > x_0) local2.field_C = local2.field_0;
            Object_15* refreshWorld{};
            if (self->field_C8 == 0) {
                refreshWorld = exe::EntityPose_RefreshWorld(self, object2);
                x_182 = local2.field_18;
            }
            else {
                refreshWorld = object2;
            }
            local2.field_18 = local2.field_C;
            local = local2.field_C - x_182;
            const float local3 = local;
            local = local3 * object2->field_20;
            local2.field_4 = object2->field_24 * local3;
            local2.field_10 = local3 * object2->field_28;
            at<float>(&self->field_CC, 588) = local + at<float>(&self->field_CC, 588);
            at<float>(&self->field_CC, 592) += local2.field_4;
            at<float>(&self->field_CC, 596) = local2.field_10 + at<float>(&self->field_CC, 596);
            object2 = refreshWorld;
        }
        EntityPose* entityPose = pointer<EntityPose>(at<s32>(&self->field_CC, 944));
        if (entityPose && at<float>(&self->field_CC, 960) > 0.0f) {
            if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, object2);
            exe::Vector3f_TransformAffinePoint(advance(&self->field_CC, 948), &vector3f2.field_C, &entityPose->world);
            vector3f.field_0 = vector3f2.field_C;
            void* p = as<void>(advance(&self->field_CC, 68));
            vector3f.field_4 = vector3f2.field_10;
            vector3f.field_8 = vector3f2.field_14;
            exe::Vector3f_TransformAffinePoint(&vector3f, &vector3f2, p);
            const float x_8 = vector3f2.field_8;
            vector3f2.field_18 = vector3f2.field_0;
            vector3f2.field_1C.field_0 = vector3f2.field_4;
            vector3f2.field_20.field_0 = vector3f2.field_8;
            if (x_8 > 5e+01f) {
                local = exe::Rocket_FlightTimeToRange(self, x_8);
                auto* result = callVirtual<Vec3*>(pointer<void>(at<s32>(&self->field_CC, 944)), 13, {&vector3f2});
                const float local4 = local;
                local = result->x * local4;
                local2.field_4 = result->y * local4;
                local2.field_10 = local4 * result->z;
                vector3f.field_0 = local + vector3f2.field_C;
                vector3f.field_4 = vector3f2.field_10 + local2.field_4;
                vector3f.field_8 = vector3f2.field_14 + local2.field_10;
                auto* result2 = exe::Vector3f_TransformAffinePointViaScratch(&vector3f2, &vector3f, p);
                const float x5 = result2->x;
                vector3f2.field_20.field_0 = result2->z;
                vector3f2.field_18 = x5;
                vector3f2.field_1C.field_0 = result2->y;
                if (vector3f2.field_20.field_0 > 5e+01f) {
                    local = exe::Math_MaxFloatByRef(&vector3f2.field_20, &local2) * 0.5f;
                    exe::Vector3f_DivideByScalarInPlace(&vector3f2.field_18, local);
                    local2.field_0 = 0.05f * at<float>(&self->field_CC, 960);
                    const float x6 = -0.0f - local2.field_0;
                    local2.field_4 = x6;
                    local = x6;
                    exe::Math_ClampInPlace(&vector3f2.field_18, &local, &local2);
                    local = local2.field_4;
                    exe::Math_ClampInPlace(&vector3f2.field_1C, &local, &local2);
                    const float x_183 = vector3f2.field_18;
                    auto* matrix = &self->field_74;
                    const float x7 = self->field_74.row * x_183;
                    vector3f.field_0 = self->field_74.forward;
                    vector3f.field_4 = self->field_74.field_24;
                    local = x7;
                    const float x_4 = matrix->field_4;
                    vector3f.field_8 = self->field_74.field_28;
                    local2.field_4 = x_4 * x_183;
                    local2.field_10 = x_183 * matrix->field_8;
                    vector3f.field_0 = local + vector3f.field_0;
                    vector3f.field_4 += local2.field_4;
                    vector3f.field_8 += local2.field_10;
                    const float x_02 = vector3f2.field_1C.field_0;
                    local = self->field_74.up * x_02;
                    local2.field_4 = self->field_74.field_14 * x_02;
                    local2.field_10 = x_02 * self->field_74.field_18;
                    vector3f.field_0 = local + vector3f.field_0;
                    vector3f.field_4 += local2.field_4;
                    vector3f.field_8 += local2.field_10;
                    exe::Matrix_SetForwardOrthonormalize(matrix, &vector3f);
                    exe::SceneNode_InvalidateSubtreePose(self);
                    vector3f2.field_0 = 0.0f;
                    vector3f2.field_4 = 0.0f;
                    vector3f2.field_8 = local2.field_18;
                    auto* result3 = exe::Vector3f_TransformDirectionOptionalNormalize(&vector3f2.field_C, &vector3f2, exe::EntityPose_GetWorldMatrix(self), 0);
                    at<float>(&self->field_CC, 588) = result3->x;
                    at<float>(&self->field_CC, 592) = result3->y;
                    at<float>(&self->field_CC, 596) = result3->z;
                }
            }
        }
    }
    if ((pointer<u8>(at<s32>(&self->field_CC, 584))[228] != 0 || g_F874FD != 0) && at<s32>(&self->field_CC, 752) != 0) {
        auto* object_15 = g_E188A8.get();
        if (object_15->field_1FE4 != 2) {
            if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, object_15);
            Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(&self->field_CC, 752)), 84));
            auto* p2 = as<Vec3>(advance(&self->field_CC, 48));
            local2.field_C = 3.4028235e+38f;
            auto* ensureSlot = exe::Recon_EnsureSlot(recon);
            auto* child_DE8 = ensureSlot->field_DE8.get();
            while (child_DE8) {
                auto* result4 = callVirtual<Object_15*>(child_DE8->field_8->entityPose_4.get(), 23, {15});
                if (u8(addressOf(result4)) != 0) {
                    auto* entityPose_4 = child_DE8->field_8->entityPose_4.get();
                    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, result4);
                    callVirtual(entityPose_4, 13, {&vector3f2.field_C});
                    local2.field_4 = p2->x;
                    local2.field_10 = entityPose_4->field_FC;
                    const float x_42 = local2.field_4;
                    const float x_10 = local2.field_10;
                    local2.field_1C = x_42 - x_10;
                    local2.field_4 = p2->y;
                    local2.field_10 = entityPose_4->field_100;
                    const float x_43 = local2.field_4;
                    const float x_102 = local2.field_10;
                    local2.field_14 = x_43 - x_102;
                    local2.field_10 = p2->z;
                    local2.field_4 = entityPose_4->field_104;
                    local2.field_8 = local2.field_10 - local2.field_4;
                    local2.field_18 = at<float>(&self->field_CC, 588) - vector3f2.field_C;
                    vector3f.field_10 = at<float>(&self->field_CC, 592) - vector3f2.field_10;
                    local2.field_20 = at<float>(&self->field_CC, 596) - vector3f2.field_14;
                    const float x_103 = vector3f.field_10;
                    const float x_184 = local2.field_18;
                    const float x_20 = local2.field_20;
                    vector3f.field_C = x_103 * x_103 + x_184 * x_184 + x_20 * x_20;
                    const float x_C2 = vector3f.field_C;
                    float x8{};
                    if (x_C2 == 0.0f) {
                        x8 = 0.0f;
                    }
                    else {
                        const float x9 = local2.field_18 * local2.field_1C + vector3f.field_10 * local2.field_14 + local2.field_20 * local2.field_8;
                        local2.field_8 = x9;
                        local2.field_20 = -local2.field_8 / x_C2;
                        x8 = !(0.0f > local2.field_20) ? local2.field_20 : 0.0f;
                        vector3f2.field_24 = x8;
                        if (vector3f2.field_24 > x1) x8 = x1;
                    }
                    local2.field_0 = x8;
                    const float x_03 = local2.field_0;
                    vector3f.field_C = vector3f2.field_C * x_03;
                    local2.field_20 = vector3f2.field_10 * x_03;
                    vector3f.field_10 = vector3f2.field_14 * x_03;
                    local2.field_8 = at<float>(&self->field_CC, 588) * x_03;
                    local2.field_14 = at<float>(&self->field_CC, 592) * x_03;
                    local2.field_1C = x_03 * at<float>(&self->field_CC, 596);
                    local2.field_8 = x_42 + local2.field_8;
                    local2.field_14 = x_43 + local2.field_14;
                    local2.field_1C = local2.field_10 + local2.field_1C;
                    local2.field_8 -= x_10;
                    local2.field_14 -= x_102;
                    local2.field_1C -= local2.field_4;
                    vector3f.field_C = local2.field_8 - vector3f.field_C;
                    local2.field_8 = local2.field_14 - local2.field_20;
                    local2.field_14 = local2.field_1C - vector3f.field_10;
                    const float x_82 = local2.field_8;
                    const float x_C3 = vector3f.field_C;
                    const float x_14 = local2.field_14;
                    local2.field_4 = x_82 * x_82 + x_C3 * x_C3 + x_14 * x_14;
                    if (local2.field_C > local2.field_4) {
                        local2.field_C = local2.field_4;
                        local = x8;
                    }
                }
                child_DE8 = child_DE8->field_4.get();
            }
            local2.field_8 = at<float>(pointer<u8>(at<s32>(&self->field_CC, 584)), 112);
            const float x_83 = local2.field_8;
            local2.field_8 = x_83 * x_83;
            if (local2.field_8 > local2.field_C) {
                const float local5 = local;
                if (x1 > local5) {
                    if (local != 0.0f) {
                        local2.field_8 = at<float>(&self->field_CC, 588) * local5;
                        local2.field_14 = at<float>(&self->field_CC, 592) * local5;
                        local2.field_1C = local5 * at<float>(&self->field_CC, 596);
                        local2.field_8 = p2->x + local2.field_8;
                        local2.field_14 = p2->y + local2.field_14;
                        local2.field_1C = p2->z + local2.field_1C;
                        vector3f2.field_0 = local2.field_8;
                        vector3f2.field_4 = local2.field_14;
                        vector3f2.field_8 = local2.field_1C;
                        exe::Entity_SetWorldPositionDirect(self, &vector3f2);
                    }
                    exe::HitRecord_Reset(&vector3f2.field_44);
                    std::memset(&vector3f2.field_28, 0, 112u);
                    const s32 value2 = at<s32>(&self->field_CC, 784);
                    vector3f2.field_30.address = at<s32>(&self->field_CC, 584);
                    vector3f2.field_28.address = addressOf(advance(&self->field_CC, 580));
                    auto* setShot = exe::HitRecord_SetShot(&vector3f2.field_44, value2);
                    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, setShot);
                    vector3f2.field_4C = p2->x;
                    vector3f2.field_50 = p2->y;
                    vector3f2.field_54 = p2->z;
                    auto* onImpact = exe::Projectile_OnImpact(1, 1, &vector3f2.field_28, 3, ::game::exe::var::nowhere);
                    if (at<s32>(&self->field_CC, 620) != 0) {
                        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, onImpact);
                        exe::PointEffect_SetWorldPoint(at<s32>(&self->field_CC, 620), p2);
                    }
                    exe::MissionEntity_Kill(self, 1);
                    exe::HitRecord_Destroy(&vector3f2.field_44);
                }
            }
        }
    }
    weapons::missile::look::stepped(addressOf(self), x1);   // ours: booster -> cruise, a fire that is missing
    weapons::missile::afterAirStep(addressOf(self), x1);   // ours: a Missile shot asks for its guidance (run later on the fixed step thread)
}

x32::Rep rows[] = {
    {::game::exe::fn::rocket::airStep, "missile_flight", "Rocket_AirStep", GAME_MEMBER(Rocket_AirStep)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::xscene7f84e0
