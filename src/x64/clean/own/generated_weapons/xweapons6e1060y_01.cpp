// xweapons6e1060y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e1060y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6e1060y {
namespace {
// 6E1060
// to polish: 25 places without a name
void BombProjectile_PlaceStepPose(DepthChargeProjectile* self, float x1) {
    Object_3* result = pointer<Object_3>(at<s32>(self, -208));
    const float x = result->field_5C * x1;
    Vec3 place{};
    Matrix matrix{};
    if (self->field_2C >= 0.0f) {
        if (self->field_74 != 0) {
            const s32 result2 = call<s32>(u32(at<s32>(pointer<u8>(at<s32>(self, -212)), 44)), advance(self, -212));
            Object_5* object = pointer<Object_5>(at<s32>(self, -996));
            auto* entityPose = as<EntityPose>(advance(self, -996));
            const s32 value = result2 != 0 ? object->field_198 : object->field_194;
            call(u32(value), entityPose, {x});
        }
        result = call<Object_3*>(u32(at<s32>(pointer<u8>(at<s32>(self, -212)), 44)), advance(self, -212));
        if (!result) {
            BombProjectile* bombProjectile = pointer<BombProjectile>(at<s32>(self, -172));
            if (bombProjectile) {
                auto* trailLastPoint = exe::BombProjectile_TrailLastPoint(bombProjectile, &place);
                auto* entityPose2 = as<EntityPose>(advance(self, -996));
                if (at<u8>(self, -796) == 0) exe::EntityPose_RefreshWorld(entityPose2, trailLastPoint);
                result = exe::PointEffect_SetWorldPoint(at<s32>(self, -172), &entityPose2->field_FC);
                if (entityPose2->worldValid == 0) result = exe::EntityPose_RefreshWorld(entityPose2, result);
                const float x2 = entityPose2->field_FC - place.x;
                const float x3 = entityPose2->field_100 - place.y;
                const float x4 = entityPose2->field_104 - place.z;
                if (x3 * x3 + x2 * x2 + x4 * x4 > 0.0001f) {
                    if (entityPose2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose2, result);
                    std::memcpy(&matrix, &entityPose2->world, 64u);
                    matrix.forward = x2;
                    matrix.field_24 = x3;
                    matrix.field_28 = x4;
                    auto* orthonormalizeBasisRows = exe::Matrix_OrthonormalizeBasisRows(&matrix);
                    if (entityPose2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose2, orthonormalizeBasisRows);
                    BombProjectile* bombProjectile2 = pointer<BombProjectile>(at<s32>(self, -172));
                    matrix.place = entityPose2->field_FC;
                    matrix.field_34 = entityPose2->field_100;
                    matrix.field_38 = entityPose2->field_104;
                    result = exe::PointEffect_SetWorldMatrix(bombProjectile2, &matrix);
                }
            }
        }
        else {
            result = pointer<Object_3>(at<s32>(self, -176) != 0 ? -1 : 0);
            if (addressOf(result) & 0xE186ECu) {
                EntityPose* entityPose3 = pointer<EntityPose>(at<s32>(self, -8));
                if (entityPose3->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose3, result);
                auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(advance(self, -168), &place, &entityPose3->world);
                result = exe::PointEffect_SetWorldPoint(at<s32>(self, -176), transformAffinePoint);
            }
        }
    }
    if (self->field_74 == 0 || !self->field_80) return;
    auto* entityPose4 = as<EntityPose>(advance(self, -996));
    if (at<u8>(self, -796) == 0) exe::EntityPose_RefreshWorld(entityPose4, result);
    auto* child_80 = self->field_80.get();
    std::memcpy(&matrix, &entityPose4->world, 64u);
    matrix.w0 = 0.0f;
    matrix.w1 = 0.0f;
    matrix.w2 = 0.0f;
    matrix.one = 1.0f;
    callVirtual(child_80->field_C.get(), 13, {&matrix});
}

// 6E1300
// to polish: 28 places without a name
void BombProjectile_TickAdvance(DepthChargeProjectile* self, float x1) {
    const float x_2C = self->field_2C;
    Object_9 local{};
    part<float>(local.items_3, 1) = x_2C;
    if (0.0f > x_2C) {
        self->field_2C = part<float>(local.items_3, 1) + x1;
        return;
    }
    if (self->field_74 == 0) return;
    const s32 value = at<s32>(pointer<u8>(at<s32>(self, -212)), 44);
    s32 value_8 = addressOf(advance(self, -212));
    const float x = at<float>(pointer<u8>(at<s32>(self, -208)), 92) * x1;
    local.field_8 = floatOf(value_8);
    const s32 result = call<s32>(u32(value), value_8);
    Object_5* object = pointer<Object_5>(at<s32>(self, -996));
    auto* entityPose = as<EntityPose>(advance(self, -996));
    const s32 value2 = result != 0 ? object->field_1A0 : object->field_19C;
    call(u32(value2), entityPose, {x});
    if (at<u8>(self, -904) != 0) {
        const float x_78 = self->field_78;
        part<float>(local.items_3, 1) = x_78;
        if (x_78 >= 0.0f) {
            self->field_78 = part<float>(local.items_3, 1) - x;
        }
        else {
            callVirtual(entityPose, 105, {as<Object_10>(local.items_3), &local.field_2});
            auto* object_3 = g_E188A8.get();
            if (object_3->field_1FE4 == 2) {
                local.field_2 = 0;
                local.items_3[0] = 0;
            }
            const s32 value3 = self != pointer<DepthChargeProjectile>(0x3E4) ? value_8 : 0;
            const s32 value4 = at<s32>(self, -12);
            if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, object_3);
            Object_3* object2 = pointer<Object_3>(at<s32>(self, -208));
            void* p = as<void>(advance(self, -124));
            const s32 value_100 = bitsOf(entityPose->field_100);
            const s32 value_104 = bitsOf(entityPose->field_104);
            const s32 value5 = at<s32>(self, -104);
            const s32 value6 = at<s32>(self, -100);
            const s32 value7 = at<s32>(self, -96);
            const s32 value8 = (addressOf(object2) & 0xFFFFFF00u) | local.field_2;
            Projectile* projectile = pointer<Projectile>((addressOf(p) & 0xFFFFFF00u) | local.items_3[0]);
            exe::Projectile_SweepStepSegment(projectile, value8, value5, value6, value7, entityPose->field_FC, value_100, value_104, value3, value4, object2, game::exe::var::nowhere, p);
            value_8 = bitsOf(local.field_8);
        }
    }
    if (g_E188A8->field_1FE4 != 2) {
        Object_3* object3 = pointer<Object_3>(at<s32>(self, -208));
        local.field_8 = x + at<float>(self, -128);
        const float x_8 = local.field_8;
        at<float>(self, -128) = x_8;
        if (x_8 > object3->field_54) {
            if (object3->field_D4.vtable != 0) {
                const s32 worldMatrix = exe::EntityPose_GetWorldMatrix(entityPose);
                Object_3* object4 = pointer<Object_3>(at<s32>(self, -208));
                exe::Effect_SpawnOrientedPointEffect(&object4->field_D4, exe::EntityPose_GetWorldPositionRefreshed(entityPose), worldMatrix + 32);
            }
            exe::Observer_NotifySlot0C(entityPose, 0, 0);
            exe::MissionEntity_Kill(entityPose, 2);
            return;
        }
    }
    exe::ProjectileShot_AdvanceOwnerGrace(value_8, x);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BombProjectile_PlaceStepPose), "auto_weapons", "BombProjectile_PlaceStepPose", GAME_MEMBER(BombProjectile_PlaceStepPose)},
    {EXE_ROW(fn::bomb::step), "auto_weapons", "BombProjectile_TickAdvance", GAME_MEMBER(BombProjectile_TickAdvance)},
};
extern "C" const x32::Fn k3a_006E1060 = GAME_MEMBER(BombProjectile_PlaceStepPose); extern "C" void k3_006E1060(x32::Cpu& c) { k3a_006E1060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E1300 = GAME_MEMBER(BombProjectile_TickAdvance); extern "C" void k3_006E1300(x32::Cpu& c) { k3a_006E1300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
