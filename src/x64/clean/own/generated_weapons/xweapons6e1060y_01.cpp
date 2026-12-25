// xweapons6e1060y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e1060y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6e1060y {
namespace {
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
    {EXE_ROW(fn::bomb::step), "auto_weapons", "BombProjectile_TickAdvance", GAME_MEMBER(BombProjectile_TickAdvance)},
};
extern "C" const x32::Fn k3a_006E1300 = GAME_MEMBER(BombProjectile_TickAdvance); extern "C" void k3_006E1300(x32::Cpu& c) { k3a_006E1300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
