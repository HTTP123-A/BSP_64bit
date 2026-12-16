// xweapons4407a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons4407a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons4407a0e {
namespace {
// 4407A0
float VehicleClass_GetUnderwaterArmourDefault(DamageableClass* self) {
    return self->field_4C;
}

// 441360
void DeviceClassRegistry_Destroy(DeviceClassRegistry* self) {
    auto* deviceClassRegistry = advance(self, 4);
    exe::DeviceClassRegistry_ResizeSlots(deviceClassRegistry, 0);
    exe::free(deviceClassRegistry->field_0);
    g_E17BF4.address = 0;
    self->field_0.address = addressOf(pointer<s32>(kText_A));
}

// 441760
Out_of_range_std* NativeLegacyOutOfRange_Copy(Out_of_range_std* self, s32 arg1) {
    exe::NativeLegacyLogicError_Copy(self, arg1);
    self->field_0 = kTable_out_of_range_std;
    return self;
}

// 441780
Object_4* DeviceClassRegistry_GetSingleton() {
    auto* object_4 = g_E17BF4.get();
    if (object_4) return object_4;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_E17BF4) {
        auto* allocate2 = as<Object_4>(allocate(16u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_DeviceClassRegistry;
            allocate2->field_4.field_0.address = 0;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
        }
        g_E17BF4.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_E17BF4);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_42 = g_E17BF4.get();
    return object_42;
}

// 4420D0
void DeviceClass_Destruct(DeviceClass* self) {
    self->field_0 = kTable_DeviceClass;
    auto* singleton = exe::DeviceClassRegistry_GetSingleton(self);
    const s32 value_6C = self->field_6C;
    auto* deviceClassRegistry = &singleton->field_4;
    if (value_6C >= singleton->field_8) exe::DeviceClassRegistry_ResizeSlots(deviceClassRegistry, value_6C + 1);
    deviceClassRegistry->field_0.get()[value_6C] = 0;
    auto* child_70 = self->field_70.get();
    if (child_70) {
        letGo(child_70);
        self->field_70.address = 0;
    }
    exe::DamageableClass_Destruct(self);
}

// 4427A0
GunRecord* GunRecord_Construct(GunRecord* self) {
    self->field_0 = kText_D;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    auto* object = &self->field_3C;
    auto* result = exe::function_440380();
    object->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::VehicleClass_GetUnderwaterArmourDefault), "auto_weapons", "VehicleClass_GetUnderwaterArmourDefault", GAME_MEMBER(VehicleClass_GetUnderwaterArmourDefault)},
    {EXE_ROW(fn::weapons::DeviceClassRegistry_Destroy), "auto_weapons", "DeviceClassRegistry_Destroy", GAME_MEMBER(DeviceClassRegistry_Destroy)},
    {EXE_ROW(fn::weapons::NativeLegacyOutOfRange_Copy), "auto_weapons", "NativeLegacyOutOfRange_Copy", GAME_MEMBER(NativeLegacyOutOfRange_Copy)},
    {EXE_ROW(fn::weapons::BSP_DeviceClassRegistry_GetSingleton), "auto_weapons", "DeviceClassRegistry_GetSingleton", GAME_STDCALL(DeviceClassRegistry_GetSingleton)},
    {EXE_ROW(fn::weapons::BSP_DeviceClass_Destruct), "auto_weapons", "DeviceClass_Destruct", GAME_MEMBER(DeviceClass_Destruct)},
    {EXE_ROW(fn::weapons::BSP_GunRecord_Construct), "auto_weapons", "GunRecord_Construct", GAME_MEMBER(GunRecord_Construct)},
};
extern "C" const x32::Fn k3a_00441780 = GAME_STDCALL(DeviceClassRegistry_GetSingleton); extern "C" void k3_00441780(x32::Cpu& c) { k3a_00441780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004420D0 = GAME_MEMBER(DeviceClass_Destruct); extern "C" void k3_004420D0(x32::Cpu& c) { k3a_004420D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004427A0 = GAME_MEMBER(GunRecord_Construct); extern "C" void k3_004427A0(x32::Cpu& c) { k3a_004427A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
