// xeffects879240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects879240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects879240e {
namespace {
// 879240
void DamageableClass_DestroyEffectVector(DamageableClass* self) {
    auto* refCount = self->refCount.get();
    if (refCount) {
        auto* ownerRows = self->ownerRows.get();
        for (; refCount != ownerRows; refCount += 12) callVirtual(refCount, 0, {0});
        exe::free(self->refCount);
    }
    self->refCount.address = 0;
    self->ownerRows.address = 0;
    self->field_C.address = 0;
}

// 879330
s32 copy_native_damageable_fake_effect_rows(s32 arg1, s32 arg2, s32 arg3) {
    exe::copy_native_damageable_fake_effect_rows(arg1, arg2, arg3);
    return (arg2 - arg1 >> 4) * 16 + arg3;
}

// 879830
void DamageableClass_DestroyEffectVectorThunk(DamageableClass* self) {
    exe::DamageableClass_DestroyEffectVector(self);
}

// 879870
void copy_backward_native_damageable_fake_effect_rows(s32 arg1, s32 arg2, s32 arg3) {
    exe::copy_backward_native_damageable_fake_effect_rows(arg1, arg2, arg3);
}

// 8799F0
Object_4* uninitialized_copy_native_damageable_fake_effect_rows(Object_3* self, Object_3* object, Object_4* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = 0;
            const s32 value_C = self->field_C;
            if (value_C != 0) {
                object2->field_C = value_C;
                call(u32(global_CE221C), 0, {value_C + 4});
            }
        }
        object2 = advance(object2, 16);
        self = advance(self, 16);
    }
}

// 87AB30
void DamageableClass_ReleaseOwnerRows(DamageableClass* self, DamageableClass* damageableClass, u32, u32) {
    for (; self != damageableClass; self = advance(self, 16)) {
        auto* child_C = self->field_C.get();
        if (child_C) {
            letGo(child_C);
            self->field_C.address = 0;
        }
    }
}

// 87AB80
void uninitialized_fill_native_damageable_fake_effect_rows_87AB80(Object_6* self, s32 extra, Object_7* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            part<float>(self->items_0, 0) = object->field_0;
            part<s32>(self->items_0, 4) = object->field_4;
            part<s32>(self->items_0, 8) = object->field_8;
            part<s32>(self->items_0, 12) = 0;
            auto* child_C = object->field_C.get();
            if (child_C) {
                part<s32>(self->items_0, 12) = addressOf(child_C);
                hold(child_C);
            }
        }
        --extra;
        self = advance(self, 16);
    }
}

// 87B5B0
void destroy_native_damageable_fake_effect_rows(s32 value, DamageableClass* damageableClass, DamageableClass* damageableClass2) {
    exe::DamageableClass_ReleaseOwnerRows(damageableClass, damageableClass2, value, damageableClass2);
}

// 87B5D0
void* uninitialized_fill_native_damageable_fake_effect_rows_87B5D0(u32 value, Object_6* object, s32 arg2, Object_7* object2) {
    exe::uninitialized_fill_native_damageable_fake_effect_rows(object, arg2, object2, value, object2, value & 0xFFFFFF00u);
    return as<void>(advance(object, arg2 * 16));
}

// 8DBCD0
// to polish: 4 places without a name
GlobalConfigEffectState* GlobalConfigEffectState_Construct(GlobalConfigEffectState* self) {
    exe::function_BF7CD1(self, 4, 3, kFunction_PointerSlot_ConstructNull, kFunction_RefCountedPointerSlot_Destroy);
    auto* object = &self->field_C;
    exe::function_BF7CD1(object, 4, 3, kFunction_PointerSlot_ConstructNull_, kFunction_RefCountedPointerSlot_Destroy_);
    self->field_18 = 0.0f;
    s32 value = 0;
    for (;;) {
        auto* child_0 = self->items_0[value].get();
        if (child_0) {
            letGo(child_0);
            self->items_0[value].address = 0;
        }
        self->items_0[value].address = 0;
        Object_12* object2 = pointer<Object_12>(at<s32>(object, value * 4));
        if (object2) {
            letGo(object2);
            at<s32>(object, value * 4) = 0;
        }
        at<s32>(object, value * 4) = 0;
        ++value;
        if (value >= 3) return self;
    }
}

// 8DBDB0
// to polish: 4 places without a name
void GlobalConfigEffectState_Destroy(GlobalConfigEffectState* self) {
    auto* object = &self->field_C;
    s32 value = 3;
    for (;;) {
        auto* child_0 = as<Object_13>(object->items_0[0].get());
        if (child_0) {
            callVirtual(child_0, 2, {0});
            auto* child_02 = as<Object_13>(object->items_0[0].get());
            if (child_02) {
                letGo(child_02);
                object->items_0[0].address = 0;
            }
            object->items_0[0].address = 0;
        }
        Object_14* object2 = pointer<Object_14>(at<s32>(object, -12));
        if (object2) {
            letGo(object2);
            at<s32>(object, -12) = 0;
        }
        at<s32>(object, -12) = 0;
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) {
            exe::destroyArray(&self->field_C, 4, 3, kFunction_RefCountedPointerSlot_Destroy_);
            exe::destroyArray(self, 4, 3, kFunction_RefCountedPointerSlot_Destroy);
            return;
        }
        value = value2;
    }
}

// 8EA4E0
void PowerUpManager_OnPowerupEffectMessage(PowerUpManager* self, Object_17* object) {
    if (g_E188A8->field_1FE4 == 2) {
        const s32 value_38 = object->field_38;
        auto* object2 = advance(&self->items_80[0], s32(u32(object->field_18) * 12));
        if (value_38 == 0) {
            PowerupModifier powerupModifier{};
            exe::STL_List_PushBack(object2, exe::PowerupModifier_Construct(&powerupModifier));
            const s32 value_24 = powerupModifier.field_24;
            powerupModifier.item = 0;
            if (value_24 != 0) {
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(powerupModifier.field_20 + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_24, sizedStoragePool, 1);
            }
            auto* child_4 = object2->field_4.get();
            const s32 value_4 = child_4->field_4;
            checked::checkIterator(u32(value_4) != addressOf(child_4));
            checked::checkIterator(u32(value_4) != object2->field_4.address);
            exe::PowerupModifier_InitFromMessage68(value_4 + 8, object);
        }
        else if (value_38 == 2) {
            for (auto* child_0 = object2->field_4->field_0.get(); child_0 != object2->field_4.get(); child_0 = child_0->field_0.get()) {
                if (exe::PowerupModifier_MatchesMessage68(&child_0->field_8, object)) {
                    checked::checkIterator(child_0 != object2->field_4.get());
                    exe::PowerUpManager_ExpireModifier(self, &child_0->field_8);
                    return;
                }
                checked::checkIterator(child_0 != object2->field_4.get());
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DamageableClass_DestroyEffectVector), "auto_effects", "DamageableClass_DestroyEffectVector", GAME_MEMBER(DamageableClass_DestroyEffectVector)},
    {EXE_ROW(fn::other::copy_native_damageable_fake_effect_rows_00879330), "auto_effects", "copy_native_damageable_fake_effect_rows", GAME_CDECL(copy_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::effects::DamageableClass_DestroyEffectVectorThunk), "auto_effects", "DamageableClass_DestroyEffectVectorThunk", GAME_MEMBER(DamageableClass_DestroyEffectVectorThunk)},
    {EXE_ROW(fn::other::copy_backward_native_damageable_fake_effect_rows_879870), "auto_effects", "copy_backward_native_damageable_fake_effect_rows", GAME_CDECL(copy_backward_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::app::uninitialized_copy_native_damageable_fake_effect), "auto_effects", "uninitialized_copy_native_damageable_fake_effect_rows", GAME_REGISTERS(uninitialized_copy_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::other::BSP_DamageableClass_ReleaseOwnerRows), "auto_effects", "DamageableClass_ReleaseOwnerRows", GAME_REGISTERS(DamageableClass_ReleaseOwnerRows)},
    {EXE_ROW(fn::app::uninitialized_fill_native_damageable_fake_effect), "auto_effects", "uninitialized_fill_native_damageable_fake_effect_rows_87AB80", GAME_REGISTERS(uninitialized_fill_native_damageable_fake_effect_rows_87AB80)},
    {EXE_ROW(fn::effects::destroy_native_damageable_fake_effect_rows), "auto_effects", "destroy_native_damageable_fake_effect_rows", GAME_MEMBER(destroy_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::app::uninitialized_fill_native_damageable_fake_effect_87B5D0), "auto_effects", "uninitialized_fill_native_damageable_fake_effect_rows_87B5D0", GAME_MEMBER(uninitialized_fill_native_damageable_fake_effect_rows_87B5D0)},
    {EXE_ROW(fn::other::BSP_GlobalConfigEffectState_Construct), "auto_effects", "GlobalConfigEffectState_Construct", GAME_MEMBER(GlobalConfigEffectState_Construct)},
    {EXE_ROW(fn::other::BSP_GlobalConfigEffectState_Destroy), "auto_effects", "GlobalConfigEffectState_Destroy", GAME_MEMBER(GlobalConfigEffectState_Destroy)},
    {EXE_ROW(fn::other::BSP_PowerUpManager_OnPowerupEffectMessage), "auto_effects", "PowerUpManager_OnPowerupEffectMessage", GAME_MEMBER(PowerUpManager_OnPowerupEffectMessage)},
};
extern "C" const x32::Fn k3a_00879330 = GAME_CDECL(copy_native_damageable_fake_effect_rows); extern "C" void k3_00879330(x32::Cpu& c) { k3a_00879330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087AB80 = GAME_REGISTERS(uninitialized_fill_native_damageable_fake_effect_rows_87AB80); extern "C" void k3_0087AB80(x32::Cpu& c) { k3a_0087AB80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00879240 = GAME_MEMBER(DamageableClass_DestroyEffectVector); extern "C" void k3_00879240(x32::Cpu& c) { k3a_00879240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00879870 = GAME_CDECL(copy_backward_native_damageable_fake_effect_rows); extern "C" void k3_00879870(x32::Cpu& c) { k3a_00879870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008799F0 = GAME_REGISTERS(uninitialized_copy_native_damageable_fake_effect_rows); extern "C" void k3_008799F0(x32::Cpu& c) { k3a_008799F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087AB30 = GAME_REGISTERS(DamageableClass_ReleaseOwnerRows); extern "C" void k3_0087AB30(x32::Cpu& c) { k3a_0087AB30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087B5D0 = GAME_MEMBER(uninitialized_fill_native_damageable_fake_effect_rows_87B5D0); extern "C" void k3_0087B5D0(x32::Cpu& c) { k3a_0087B5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DBCD0 = GAME_MEMBER(GlobalConfigEffectState_Construct); extern "C" void k3_008DBCD0(x32::Cpu& c) { k3a_008DBCD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008DBDB0 = GAME_MEMBER(GlobalConfigEffectState_Destroy); extern "C" void k3_008DBDB0(x32::Cpu& c) { k3a_008DBDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EA4E0 = GAME_MEMBER(PowerUpManager_OnPowerupEffectMessage); extern "C" void k3_008EA4E0(x32::Cpu& c) { k3a_008EA4E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
