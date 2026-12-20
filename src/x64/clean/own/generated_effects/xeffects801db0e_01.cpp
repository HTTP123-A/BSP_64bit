// xeffects801db0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects801db0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects801db0e {
namespace {
// 801DB0
RainModel* RainModel_ScalarDeletingDestructor(RainModel* self, u32 arg1) {
    exe::RainModel_Destruct(self);
    if (arg1 & 1) exe::Mit_PoolAllocator_532_2_Free(game::exe::var::data::data_F87478, self);
    return self;
}

// 802170
u32 function_802170(Object_2* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Object_3& local = argumentObject<Object_3>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (s32(u32(self->field_8) - value_4)) / 20;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (s32(u32(self->field_8) - value_4)) / 20;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        return exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value3, &local);
    }
    if (value_4 == 0) return value;
    const s32 value_82 = self->field_8;
    const u32 value5 = (s32(u32(value_82) - value_4)) / 20;
    const u32 value6 = value5;
    if (arg1 >= value6) return value6;
    checked::checkIteratorRange(value_4, value_82);
    const s32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    const s32 value7 = s32(value_42 + arg1 * 20);
    local.field_4 = value_42;
    checked::checkIteratorPoint(self, value7);
    const u32 result = exe::function_801A50(self, &local, self, value7, self, value_82);
    return result;
}

// 802250
// to polish: 3 places without a name
RainModel* RainModel_Construct(RainModel* self, u32 arg1) {
    exe::GeneratedModel_Construct(self, arg1);
    self->object = kTable_RainModel;
    self->field_188 = 0;
    self->field_18C = 0;
    self->field_190 = 0;
    self->field_1AC = 0;
    self->field_1B0.address = 0;
    self->field_1B4 = 0;
    self->field_1B8.address = 0;
    self->field_1BC = 0;
    self->field_1C0.address = 0;
    const s32 value = (((((((arg1 & 0xFF00FFFFu) | 0xD00000u) & 0xFFFF00FFu) | 0xD000u) & 0xFFFFFF00u) | 0xFFu) & 0xFFFFFFu) | 0x80000000u;
    self->field_1C4 = 0;
    self->field_1C8 = 0;
    self->field_1F4 = value;
    auto* child_1B0 = self->field_1B0.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_1B0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1B0, 4)}) == 0) callVirtual(child_1B0, 0);
        self->field_1B0.address = 0;
    }
    self->field_1B0.address = 0;
    auto* child_1B8 = self->field_1B8.get();
    if (child_1B8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1B8, 4)}) == 0) callVirtual(child_1B8, 0);
        self->field_1B8.address = 0;
    }
    self->field_1B8.address = 0;
    auto* child_1C0 = self->field_1C0.get();
    if (child_1C0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C0, 4)}) == 0) callVirtual(child_1C0, 0);
        self->field_1C0.address = 0;
    }
    self->field_1C0.address = 0;
    g_F87470 = 1.0f;
    return self;
}

// 80FF80
UnitMessage* UnitMessage_HullImpactEffect_Construct(UnitMessage* self, s32 arg1, Vec3* to) {
    exe::SessionMessage_ConstructBase(self, 144);
    self->unitId = 0;
    self->isFromGuest = 0;
    self->field_1C = arg1;
    self->field_4 = 1;
    self->table = kText_v;
    self->field_20 = to->x;
    self->field_24 = to->y;
    self->field_28 = to->z;
    return self;
}

// 815AA0
void UnitInstance_PublishEffectIntensity(UnitInstance* self, float x1) {
    float x_2F4{};
    if (g_F87152 == 0 && self->field_2F0 == 0) {
        x_2F4 = self->field_2F4;
    }
    else {
        x_2F4 = 1.0f;
    }
    auto* effectGroup_9F0 = self->effectGroup_9F0.get();
    if (effectGroup_9F0) exe::EffectGroup_SetScalar(effectGroup_9F0, x_2F4 * x1);
    auto* effectGroup_9F4 = self->effectGroup_9F4.get();
    if (effectGroup_9F4) exe::EffectGroup_SetScalar(effectGroup_9F4, x_2F4 * x1);
    if (self->field_9D0 != x_2F4) {
        auto* effectGroup_9E8 = self->effectGroup_9E8.get();
        self->field_9D0 = x_2F4;
        if (effectGroup_9E8) exe::EffectGroup_SetScalar(effectGroup_9E8, x_2F4);
        auto* effectGroup_9EC = self->effectGroup_9EC.get();
        if (effectGroup_9EC) exe::EffectGroup_SetScalar(effectGroup_9EC, x_2F4);
        auto* effectGroup_A00 = self->effectGroup_A00.get();
        if (effectGroup_A00) exe::EffectGroup_SetScalar(effectGroup_A00, x_2F4);
        auto* effectGroup_A04 = self->effectGroup_A04.get();
        if (effectGroup_A04) exe::EffectGroup_SetScalar(effectGroup_A04, x_2F4);
        auto* effectGroup_A08 = self->effectGroup_A08.get();
        if (effectGroup_A08) exe::EffectGroup_SetScalar(effectGroup_A08, x_2F4);
        auto* effectGroup_A0C = self->effectGroup_A0C.get();
        if (effectGroup_A0C) exe::EffectGroup_SetScalar(effectGroup_A0C, x_2F4);
        for (s32 i = 0; i < self->partCount; ++i) {
            auto* child_A14 = self->field_A14.get();
            auto* p = as<Ref<EffectGroup>>(child_A14 + i);
            if (child_A14[i] != 0) exe::EffectGroup_SetScalar(*p, x_2F4);
        }
        auto* effectGroup_B44 = self->effectGroup_B44.get();
        if (effectGroup_B44) exe::EffectGroup_SetScalar(effectGroup_B44, x_2F4);
        auto* effectGroup_B48 = self->effectGroup_B48.get();
        if (effectGroup_B48) exe::EffectGroup_SetScalar(effectGroup_B48, x_2F4);
        auto* effectGroup_B4C = self->effectGroup_B4C.get();
        if (effectGroup_B4C) exe::EffectGroup_SetScalar(effectGroup_B4C, x_2F4);
        auto* effectGroup_B50 = self->effectGroup_B50.get();
        if (effectGroup_B50) exe::EffectGroup_SetScalar(effectGroup_B50, x_2F4);
        auto* object = &self->attachSlots;
        s32 value = 5;
        for (;;) {
            auto* effectGroup_0 = object->effectGroup_0.get();
            if (effectGroup_0) exe::EffectGroup_SetScalar(effectGroup_0, x_2F4);
            object = advance(object, 4);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
}

// 818100
void UnitPoseHistoryRing_Destruct(UnitPoseHistoryRing* self) {
    self->vptr = kTable_UnitPoseHistoryRing;
    exe::CriticalSection_DestroyOwned(&self->criticalSection);
}

// 818110
ShipExplosionFailureTask* ShipExplosionFailureTask_Construct(ShipExplosionFailureTask* self, TickSubnode* tickSubnode, s32 arg2, float x3, float x4, float x5, float x6, float x7, s32 arg8) {
    Object_16& local = argumentObject<Object_16>(1);
    EffectHandle& effectHandle = argumentObject<EffectHandle>(6);
    auto* tickSubnode_0 = local.tickSubnode_0.get();
    self->table = kTable_CommandControllerBase;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_11 = 1;
    self->field_14 = 0;
    self->field_18 = 2;
    exe::TickSubnode_Reparent(tickSubnode_0, self);
    const float x_8 = local.field_8;
    const s32 value_4 = local.field_4;
    self->table = kTable_ShipExplosionFailureTask;
    self->field_1C.field_0 = x_8;
    self->field_20 = local.field_C;
    self->field_24 = local.field_10;
    self->field_28 = effectHandle.field_0;
    self->field_2C = effectHandle.field_4;
    self->field_30 = value_4;
    self->tickSubnode_34.address = 0;
    const s32 value_8 = effectHandle.field_8;
    TickSubnode* tickSubnode_02{};
    u32 value{};
    Object_16* acquire{};
    if (value_8 <= 0) {
        local.tickSubnode_0.address = 0;
        acquire = &local;
        value = 2u;
        tickSubnode_02 = nullptr;
    }
    else {
        acquire = exe::EffectHandle_Acquire(&effectHandle, value_8, 1);
        tickSubnode_02 = local.tickSubnode_0.get();
        value = 1u;
    }
    auto* tickSubnode_03 = acquire->tickSubnode_0.get();
    auto* tickSubnode_34 = self->tickSubnode_34.get();
    if (tickSubnode_34 != tickSubnode_03) {
        self->tickSubnode_34.address = addressOf(tickSubnode_03);
        hold(tickSubnode_03);
        if (tickSubnode_34 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&tickSubnode_34->field_4}) == 0) {
            callVirtual(tickSubnode_34, 0);
        }
    }
    if (value & 2) {
        value &= 0xFDu;
        if (tickSubnode_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&tickSubnode_02->field_4}) == 0) {
            callVirtual(tickSubnode_02, 0);
        }
    }
    if (value & 1) {
        const float x_0 = effectHandle.field_0;
        if (bitsOf(x_0) != 0u && call<s32>(imported(kImport_InterlockedDecrement), 0, {s32(bitsOf(x_0)) + 4}) == 0) {
            callVirtual(pointer<void>(bitsOf(x_0)), 0);
        }
    }
    return self;
}

// 818290
void ShipExplosionFailureTask_Destruct(ShipExplosionFailureTask* self) {
    auto* tickSubnode_34 = self->tickSubnode_34.get();
    if (tickSubnode_34) {
        letGo(tickSubnode_34);
        self->tickSubnode_34.address = 0;
    }
    exe::TickSubnode_BaseCleanup(self);
}

// 818970
// to polish: long
void ShipUnit_StopWreckEffects(ShipUnit* self) {
    const s32 global_CE2220 = g_CE2220;
    auto* pointEffect_BB0 = self->pointEffect_BB0.get();
    if (pointEffect_BB0) {
        exe::PointEffect_StopChildren(pointEffect_BB0);
        pointEffect_BB0->field_9 = 1;
        auto* pointEffect_BB02 = self->pointEffect_BB0.get();
        if (pointEffect_BB02) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_BB02->field_4}) == 0) callVirtual(pointEffect_BB02, 0);
            self->pointEffect_BB0.address = 0;
        }
        self->pointEffect_BB0.address = 0;
        auto* child_BC0 = self->field_BC0.get();
        if (child_BC0) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_BC0, 4)}) == 0) callVirtual(child_BC0, 0);
            self->field_BC0.address = 0;
        }
        self->field_BC0.address = 0;
    }
    auto* pointEffect_BAC = self->pointEffect_BAC.get();
    if (pointEffect_BAC) {
        exe::PointEffect_StopChildren(pointEffect_BAC);
        pointEffect_BAC->field_9 = 1;
        auto* pointEffect_BAC2 = self->pointEffect_BAC.get();
        if (pointEffect_BAC2) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_BAC2->field_4}) == 0) callVirtual(pointEffect_BAC2, 0);
            self->pointEffect_BAC.address = 0;
        }
        self->pointEffect_BAC.address = 0;
        auto* child_BBC = self->field_BBC.get();
        if (child_BBC) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_BBC, 4)}) == 0) callVirtual(child_BBC, 0);
            self->field_BBC.address = 0;
        }
        self->field_BBC.address = 0;
    }
    auto* pointEffect_BA4 = self->pointEffect_BA4.get();
    if (pointEffect_BA4) {
        exe::PointEffect_StopChildren(pointEffect_BA4);
        pointEffect_BA4->field_9 = 1;
        auto* pointEffect_BA42 = self->pointEffect_BA4.get();
        if (pointEffect_BA42) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_BA42->field_4}) == 0) callVirtual(pointEffect_BA42, 0);
            self->pointEffect_BA4.address = 0;
        }
        self->pointEffect_BA4.address = 0;
        auto* child_BB4 = self->field_BB4.get();
        if (child_BB4) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_BB4, 4)}) == 0) callVirtual(child_BB4, 0);
            self->field_BB4.address = 0;
        }
        self->field_BB4.address = 0;
    }
    auto* pointEffect_BA8 = self->pointEffect_BA8.get();
    if (pointEffect_BA8) {
        exe::PointEffect_StopChildren(pointEffect_BA8);
        pointEffect_BA8->field_9 = 1;
        auto* pointEffect_BA82 = self->pointEffect_BA8.get();
        if (pointEffect_BA82) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_BA82->field_4}) == 0) callVirtual(pointEffect_BA82, 0);
            self->pointEffect_BA8.address = 0;
        }
        self->pointEffect_BA8.address = 0;
        auto* child_BB8 = self->field_BB8.get();
        if (child_BB8) {
            if (call<s32>(u32(global_CE2220), 0, {advance(child_BB8, 4)}) == 0) callVirtual(child_BB8, 0);
            self->field_BB8.address = 0;
        }
        self->field_BB8.address = 0;
    }
    auto* pointEffect_9F0 = self->pointEffect_9F0.get();
    if (pointEffect_9F0) {
        exe::PointEffect_StopChildren(pointEffect_9F0);
        pointEffect_9F0->field_9 = 1;
        auto* pointEffect_9F02 = self->pointEffect_9F0.get();
        if (pointEffect_9F02) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_9F02->field_4}) == 0) callVirtual(pointEffect_9F02, 0);
            self->pointEffect_9F0.address = 0;
        }
        self->pointEffect_9F0.address = 0;
    }
    auto* pointEffect_9F4 = self->pointEffect_9F4.get();
    if (pointEffect_9F4) {
        exe::PointEffect_StopChildren(pointEffect_9F4);
        pointEffect_9F4->field_9 = 1;
        auto* pointEffect_9F42 = self->pointEffect_9F4.get();
        if (pointEffect_9F42) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_9F42->field_4}) == 0) callVirtual(pointEffect_9F42, 0);
            self->pointEffect_9F4.address = 0;
        }
        self->pointEffect_9F4.address = 0;
    }
    auto* pointEffect_9E8 = self->pointEffect_9E8.get();
    if (pointEffect_9E8) {
        exe::PointEffect_StopChildren(pointEffect_9E8);
        pointEffect_9E8->field_9 = 1;
        auto* pointEffect_9E82 = self->pointEffect_9E8.get();
        if (pointEffect_9E82) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_9E82->field_4}) == 0) callVirtual(pointEffect_9E82, 0);
            self->pointEffect_9E8.address = 0;
        }
        self->pointEffect_9E8.address = 0;
    }
    auto* pointEffect_9EC = self->pointEffect_9EC.get();
    if (pointEffect_9EC) {
        exe::PointEffect_StopChildren(pointEffect_9EC);
        pointEffect_9EC->field_9 = 1;
        auto* pointEffect_9EC2 = self->pointEffect_9EC.get();
        if (pointEffect_9EC2) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_9EC2->field_4}) == 0) callVirtual(pointEffect_9EC2, 0);
            self->pointEffect_9EC.address = 0;
        }
        self->pointEffect_9EC.address = 0;
    }
    auto* object = &self->field_A00;
    s32 value = 4;
    for (;;) {
        auto* pointEffect_0 = object->pointEffect_0.get();
        if (pointEffect_0) {
            exe::PointEffect_StopChildren(pointEffect_0);
            pointEffect_0->field_9 = 1;
        }
        auto* pointEffect_02 = object->pointEffect_0.get();
        if (pointEffect_02) {
            letGo(pointEffect_02);
            object->pointEffect_0.address = 0;
        }
        object->pointEffect_0.address = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_A14 = self->field_A14.get();
    auto* p = child_A14 + self->field_A18;
    for (; child_A14 != p; ++child_A14) {
        auto* child_A142 = (*child_A14).get();
        if (child_A142) {
            exe::PointEffect_StopChildren(child_A142);
            child_A142->field_9 = 1;
            auto* child_A143 = (*child_A14).get();
            if (child_A143) {
                letGo(child_A143);
                (*child_A14).address = 0;
            }
            (*child_A14).address = 0;
        }
    }
    u32 value3 = 0u;
    for (;;) {
        auto* child_1118 = self->field_1118.get();
        if (!child_1118 || value3 >= u32(s32(u32(self->field_111C) - addressOf(child_1118)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x1114), value3);
        auto* child_11182 = self->field_1118.get();
        const s32 value4 = value3 * 4;
        if (at<s32>(child_11182, value4) != 0) {
            checked::checkIndex<4>(advance(self, 0x1114), value3);
            PointEffect* pointEffect = pointer<PointEffect>(at<s32>(self->field_1118, value4));
            exe::PointEffect_StopChildren(pointEffect);
            pointEffect->field_9 = 1;
            checked::checkIndex<4>(advance(self, 0x1114), value3);
            auto* p2 = as<Ref<Object_28>>(advance(self->field_1118, value4));
            auto* p22 = (*p2).get();
            if (p22) {
                letGo(p22);
                (*p2).address = 0;
            }
            (*p2).address = 0;
        }
        ++value3;
    }
    auto* object2 = &self->field_B54;
    s32 value5 = 5;
    s32 value6{};
    for (;;) {
        auto* pointEffect_03 = object2->pointEffect_0.get();
        if (pointEffect_03) {
            exe::PointEffect_StopChildren(pointEffect_03);
            pointEffect_03->field_9 = 1;
            auto* pointEffect_04 = object2->pointEffect_0.get();
            if (pointEffect_04) {
                letGo(pointEffect_04);
                object2->pointEffect_0.address = 0;
            }
            object2->pointEffect_0.address = 0;
        }
        object2 = advance(object2, 4);
        value6 = value5 - 1;
        if (value5 == 1) break;
        value5 = value6;
    }
    auto* object3 = &self->field_B44;
    s32 value7 = value6 + 4;
    for (;;) {
        auto* pointEffect_05 = object3->pointEffect_0.get();
        if (pointEffect_05) {
            exe::PointEffect_StopChildren(pointEffect_05);
            pointEffect_05->field_9 = 1;
            auto* pointEffect_06 = object3->pointEffect_0.get();
            if (pointEffect_06) {
                letGo(pointEffect_06);
                object3->pointEffect_0.address = 0;
            }
            object3->pointEffect_0.address = 0;
        }
        object3 = advance(object3, 4);
        const s32 value8 = value7 - 1;
        if (value7 == 1) return;
        value7 = value8;
    }
}

// 81B630
void ShipSectionFailure_FireEffectAndEvent(ShipExplosionFailureTask* self, u32) {
    const s32 value_4 = self->field_4;
    auto* entityPose = value_4 == 0 ? nullptr : pointer<EntityPose>(value_4 - 784);
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, value_4);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    exe::Vector3f_TransformAffinePoint(&self->field_1C, &string, &entityPose->world);
    auto* tickSubnode_34 = self->tickSubnode_34.get();
    Vec3 place{};
    place.x = floatOf(string.length);
    TickSubnode* tickSubnode = pointer<TickSubnode>(tickSubnode_34 ? -1 : 0);
    place.y = floatOf(string.characters.address);
    place.z = at<float>(&string, 8);
    Object_29 local{};
    if (addressOf(tickSubnode) & 0xE17BF8u) {
        const s32 value_19EC = g_E188A8->field_19EC;
        local.field_C = 0;
        local.field_8 = 0;
        local.field_4.address = addressOf(&place);
        local.table = addressOf(tickSubnode);
        PointEffect pointEffect{};
        pointEffect.table = addressOf(&local);
        local.table = 0u;
        auto* tickSubnode_342 = self->tickSubnode_34.get();
        if (tickSubnode_342) {
            local.table = addressOf(tickSubnode_342);
            hold(tickSubnode_342);
        }
        auto* fromPosition = exe::PointEffect_CreateFromPosition(&pointEffect, value_19EC, local.table, local.field_4, local.field_8, local.field_C);
        auto* fromPosition2 = (*fromPosition).get();
        Object_29* table = pointer<Object_29>(pointEffect.table);
        if (table && call<s32>(imported(kImport_InterlockedDecrement), 0, {&table->field_4}) == 0) callVirtual(table, 0);
        fromPosition2->field_9 = 1;
    }
    const float x_2C = self->field_2C;
    local.field_C = bitsOf(x_2C);
    callVirtual(entityPose, 107, {local.field_C});
    callVirtual(self, 4 /* stub */);
    string.construct(pointer<char>(kText_Explosion));
    local.field_C = bitsOf(0.0f);
    exe::WarningManager_FireFailure(g_F8A0C4, entityPose, &string, local.field_C);
    string.destroy();
}

// 81C830
void UnitInstance_ApplyControlledEffectScalar(SubmarineUnit* self, Object_36* object, EffectGroup* effectGroup) {
    Ref<EffectGroup> local{};
    local.address = addressOf(effectGroup);
    self->field_700 = g_F876A4;
    if (object) {
        const s32 value_80 = object->field_354->field_80;
        if (value_80 == 2 || value_80 == 3 || value_80 == 4 || value_80 == 6) self->field_708 = self->field_700;
        auto* local2 = local.get();
        if (local2) {
            const s32 value_802 = object->field_3F4->field_80;
            if (value_802 == 2 || value_802 == 3 || value_802 == 4) {
                local.address = addressOf(local2);
                const s32 value = addressOf(advance(local2, 4));
                call(imported(kImport_InterlockedIncrement), 0, {value});
                const float x = self->field_1008 == 0 ? 1.0f : 0.0f;
                exe::EffectGroup_SetScalar(local2, x);
                exe::LiveEffectReferences_Append(&self->field_FFC, &local);
                if (call<s32>(imported(kImport_InterlockedDecrement), 0, {value}) == 0) callVirtual(local2, 0);
            }
        }
    }
}

// 81DBD0
Object_40* function_81DBD0(Object_39* self, Object_40* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 value_8 = self->field_8;
        exe::STL_CopyRefPtr(arg5, value_8, arg3);
        const s32 value = arg3 + (value_8 - arg5 >> 3) * 8;
        exe::STL_DestroyRangeRefPtrPair(value, self->field_8, self, object);
        self->field_8 = value;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::RainModel_ScalarDeletingDestructor), "auto_effects", "RainModel_ScalarDeletingDestructor", GAME_MEMBER(RainModel_ScalarDeletingDestructor)},
    {EXE_ROW(fn::effects::fn_802170), "auto_effects", "function_802170", GAME_MEMBER(function_802170)},
    {EXE_ROW(fn::models::BSP_RainModel_Construct), "auto_effects", "RainModel_Construct", GAME_MEMBER(RainModel_Construct)},
    {EXE_ROW(fn::unitMessage::hullImpactEffectConstruct), "auto_effects", "UnitMessage_HullImpactEffect_Construct", GAME_MEMBER(UnitMessage_HullImpactEffect_Construct)},
    {EXE_ROW(fn::effects::UnitInstance_PublishEffectIntensity), "auto_effects", "UnitInstance_PublishEffectIntensity", GAME_MEMBER(UnitInstance_PublishEffectIntensity)},
    {EXE_ROW(fn::effects::UnitPoseHistoryRing_Destruct), "auto_effects", "UnitPoseHistoryRing_Destruct", GAME_MEMBER(UnitPoseHistoryRing_Destruct)},
    {EXE_ROW(fn::failure::startExplosionTask), "auto_effects", "ShipExplosionFailureTask_Construct", GAME_MEMBER(ShipExplosionFailureTask_Construct)},
    {EXE_ROW(fn::effects::ShipExplosionFailureTask_Destruct), "auto_effects", "ShipExplosionFailureTask_Destruct", GAME_MEMBER(ShipExplosionFailureTask_Destruct)},
    {EXE_ROW(fn::ships::BSP_ShipUnit_StopWreckEffects), "auto_effects", "ShipUnit_StopWreckEffects", GAME_MEMBER(ShipUnit_StopWreckEffects)},
    {EXE_ROW(fn::effects::ShipSectionFailure_FireEffectAndEvent), "auto_effects", "ShipSectionFailure_FireEffectAndEvent", GAME_MEMBER(ShipSectionFailure_FireEffectAndEvent)},
    {EXE_ROW(fn::effects::UnitInstance_ApplyControlledEffectScalar), "auto_effects", "UnitInstance_ApplyControlledEffectScalar", GAME_MEMBER(UnitInstance_ApplyControlledEffectScalar)},
    {EXE_ROW(fn::effects::fn_81DBD0), "auto_effects", "function_81DBD0", GAME_MEMBER(function_81DBD0)},
};
extern "C" const x32::Fn k3a_00818970 = GAME_MEMBER(ShipUnit_StopWreckEffects); extern "C" void k3_00818970(x32::Cpu& c) { k3a_00818970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00802170 = GAME_MEMBER(function_802170); extern "C" void k3_00802170(x32::Cpu& c) { k3a_00802170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00802250 = GAME_MEMBER(RainModel_Construct); extern "C" void k3_00802250(x32::Cpu& c) { k3a_00802250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081DBD0 = GAME_MEMBER(function_81DBD0); extern "C" void k3_0081DBD0(x32::Cpu& c) { k3a_0081DBD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
