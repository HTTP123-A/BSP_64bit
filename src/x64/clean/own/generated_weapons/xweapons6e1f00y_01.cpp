// xweapons6e1f00y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e1f00y_calls.h"

namespace game::xweapons6e1f00y {
namespace {
// 6E1F00
// to polish: 9 places without a name
void BombRack_DropCone(DepthChargeProjectile* self, s32 extra, Vec3* to, Vec3* to2) {
    auto* entityPose = as<EntityPose>(advance(self, -784));
    if (at<u8>(self, -584) == 0) exe::EntityPose_RefreshWorld(entityPose, extra);
    u32 local[16]{};
    std::memcpy(local, &entityPose->world, 64u);
    const s32 ancestorOfKind = exe::Entity_FindAncestorOfKind(entityPose, 5);
    if (ancestorOfKind != 0) {
        callVirtual(entityPose, 100, {ancestorOfKind, local});
        self->field_38 = to2->x;
        self->field_3C = to2->y;
        self->field_40 = to2->z;
        self->field_3C = 0.0f;
    }
    auto* matrix = as<Matrix>(advance(self, -668));
    exe::Matrix_Copy4x4X87(matrix, local);
    auto* child_154 = self->field_154.get();
    if (child_154) exe::Node_SetParent(child_154->node_C, 0);
    callVirtual(entityPose, 43, {0});
    self->field_148 = 1;
    auto* sceneNode_48 = entityPose->sceneNode_48.get();
    entityPose->worldValid = 0;
    entityPose->clearedOnRefresh = 0;
    while (sceneNode_48) {
        exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
        sceneNode_48 = sceneNode_48->sceneNode_44.get();
    }
    const float x = to->x;
    if (x != 1.0f || to->y != 1.0f || to->z != 1.0f) {
        const float x_C = self->field_C;
        const float x_8 = self->field_8;
        const float x_10 = self->field_10;
        const float x2 = x_C * x_C + x_8 * x_8 + x_10 * x_10;
        const float x3 = !(x2 > 1e-10) ? 0.0f : std::sqrt(x2);
        const float z = to->z;
        const float y = to->y;
        const float x4 = matrix->field_4 * x * x3 + at<float>(self, -648) * y * x3;
        const float x5 = x3 * x * matrix->field_8 + y * at<float>(self, -644) * x3;
        const float x6 = x * matrix->row * x3 + y * at<float>(self, -652) * x3 + at<float>(self, -636) * z * x3;
        self->field_8 = x6;
        self->field_C = x4 + at<float>(self, -632) * z * x3;
        self->field_10 = x5 + z * at<float>(self, -628) * x3;
    }
    const s32 result = callVirtual<s32>(self, 15 /* IgniteMotor */);
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result);
    const float sampleWaterHeight = exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, entityPose->field_FC, entityPose->field_100);
    Object_7* table = pointer<Object_7>(self->table);
    s32 value_24{};
    if (floatOf(entityPose->field_100) > sampleWaterHeight) {
        value_24 = table->field_24;
        self->field_44 = 1;
    }
    else {
        value_24 = table->field_28;
        self->field_44 = 0;
    }
    call(u32(value_24), self, {0});
    call(u32(self->field_D4->field_C), &self->field_D4);
}

// 6E6490
// to polish: 29 places without a name
void Projectile_TickAdvance(ProjectileTickableEntity* self, float x1) {
    const s32 value = at<s32>(pointer<u8>(at<s32>(self, -212)), 44);
    auto* p = as<Ref<Object_10>>(advance(self, -212));
    const float x = at<float>(pointer<u8>(at<s32>(self, -208)), 92) * x1;
    at<float>(self, -128) += x;
    const s32 result = call<s32>(u32(value), p);
    Object_11* object = pointer<Object_11>(at<s32>(self, -580));
    auto* p2 = as<Ref<Object_11>>(advance(self, -580));
    const s32 value2 = result == 0 ? object->field_11C : object->field_120;
    const u32 result2 = call<u32>(u32(value2), p2, {x});
    EntityPose* entityPose = pointer<EntityPose>(at<s32>(self, -8));
    const s32 value3 = (result2 & 0xFFFFFF00u) | entityPose->field_5C;
    if (u8(value3) != 0) {
        auto* object_6 = g_E188A8.get();
        const bool yes = object_6->field_1FE4 != 2;
        auto* p3 = self != pointer<ProjectileTickableEntity>(0x244) ? p : nullptr;
        const s32 value4 = at<s32>(self, -12);
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, value3);
        void* p4 = as<void>(advance(self, -124));
        Projectile* projectile = pointer<Projectile>(yes);
        const s32 value_FC = entityPose->field_FC;
        const s32 value5 = (addressOf(p4) & 0xFFFFFF00u) | 1;
        const s32 value_100 = entityPose->field_100;
        const s32 value_104 = entityPose->field_104;
        const s32 value6 = at<s32>(self, -104);
        const s32 value7 = at<s32>(self, -100);
        const s32 value8 = at<s32>(self, -96);
        exe::Projectile_SweepStepSegment(projectile, value5, value6, value7, value8, value_FC, value_100, value_104, p3, value4, at<s32>(self, -208), game::exe::var::nowhere, p4);
    }
    if (at<float>(self, -128) > at<float>(pointer<u8>(at<s32>(self, -208)), 84)) {
        exe::Observer_NotifySlot0C(at<s32>(self, -8), 0, 0);
        exe::MissionEntity_Kill(at<s32>(self, -8), 2);
    }
}

// ---- functions whose arguments come in registers
void enter_6E1F00(Cpu& c) { enterPrivate(c, 2, [&] { return BombRack_DropCone(incoming<DepthChargeProjectile*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<Vec3*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BombRack_DropCone), "auto_weapons", "BombRack_DropCone", enter_6E1F00},
    {EXE_ROW(fn::shot::shellStep), "auto_weapons", "Projectile_TickAdvance", GAME_MEMBER(Projectile_TickAdvance)},
};
const bool installed = install(rows);
}  // namespace
}
