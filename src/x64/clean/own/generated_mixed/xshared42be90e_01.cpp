// xshared42be90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared42be90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared42be90e {
namespace {
// 42BE90
float Math_AbsFloatByRef_Provisional(Math* self) {
    const float x_0 = self->field_0;
    if (!(x_0 > 0.0f)) return -0.0f - x_0;
    return x_0;
}

// 42EC50
void ObserverRef_OnObservedReleased(FrontEndManager* self, Object_3* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 4312B0
void GlobalConfigStringFields_Destroy(GlobalConfigStringFields* self) {
    self->field_30.destroy();
    self->field_28.destroy();
    self->field_20.destroy();
    self->field_18.destroy();
    self->field_10.destroy();
    self->field_8.destroy();
    as<String>(self)->destroy();
}

// 432380
FourVectorRecord* FourVectorRecord_Construct(FourVectorRecord* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    return self;
}

// 4324A0
void NativeStringVector_DestroyStorage(Object_8* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, self->field_8, self, self);
        exe::free(self->field_4);
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
}

// 4324E0
GlobalConfig* GlobalConfig_Construct(GlobalConfig* self) {
    self->field_0 = kTable_GlobalConfig;
    self->field_C.field_4 = 0;
    self->field_C.field_8 = 0;
    self->field_C.field_C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->limboTexts.field_0 = 0;
    self->limboTexts.field_4 = 0;
    self->limboTexts.field_8.length = 0;
    self->limboTexts.field_8.characters.address = 0;
    self->limboTexts.field_10.length = 0;
    self->limboTexts.field_10.characters.address = 0;
    self->limboTexts.field_18.length = 0;
    self->limboTexts.field_18.characters.address = 0;
    self->limboTexts.field_20.length = 0;
    self->limboTexts.field_20.characters.address = 0;
    self->limboTexts.field_28.length = 0;
    self->limboTexts.field_28.characters.address = 0;
    self->limboTexts.field_30.length = 0;
    self->limboTexts.field_30.characters.address = 0;
    exe::GlobalConfigEffectState_Construct(&self->field_2C0);
    return self;
}

// 4325B0
void GlobalConfig_Destroy(GlobalConfig* self) {
    exe::GlobalConfigEffectState_Destroy(&self->field_2C0);
    exe::GlobalConfigStringFields_Destroy(&self->limboTexts);
    exe::GlobalConfigVectorFields_Destroy(&self->field_1C);
    const s32 value_4 = self->field_C.field_4;
    auto* object = &self->field_C;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    g_F878E4 = 0;
    self->field_0 = kText_A;
}

// 435770
void VehicleClassRegistry_DestructSingletonBase(VehicleClassRegistry* self) {
    g_F8A0B8 = 0;
    self->slots.address = addressOf(pointer<Ref<Object_14>>(kText_A));
}

// 436430
// to polish: 4 places without a name
void WideString_Destruct(WideString* self) {
    const s32 text2 = self->text;
    if (text2 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(self, 0) * 2 + 2);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, text2, sizedStoragePool, 1);
    }
}

// 438E10
void* CString_CompareInsensitive(CString* self, CString* rhs) {
    if (self == rhs) return nullptr;
    if (!self) return pointer<void>(0xFFFFFFFF);
    if (rhs) return pointer<void>(exe::stricmp(self, rhs));
    return &rhs->field_1;
}

// 439750
s32 function_439750(s32 value) {
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Math_AbsFloatByRef_Provisional), "auto_mixed", "Math_AbsFloatByRef_Provisional", GAME_MEMBER(Math_AbsFloatByRef_Provisional)},
    {EXE_ROW(fn::mixed::ObserverRef_OnObservedReleased), "auto_mixed", "ObserverRef_OnObservedReleased", GAME_MEMBER(ObserverRef_OnObservedReleased)},
    {EXE_ROW(fn::other::BSP_GlobalConfigStringFields_Destroy), "auto_mixed", "GlobalConfigStringFields_Destroy", GAME_MEMBER(GlobalConfigStringFields_Destroy)},
    {EXE_ROW(fn::other::BSP_FourVectorRecord_Construct_00432380), "auto_mixed", "FourVectorRecord_Construct", GAME_MEMBER(FourVectorRecord_Construct)},
    {EXE_ROW(fn::other::BSP_NativeStringVector_DestroyStorage), "auto_mixed", "NativeStringVector_DestroyStorage", GAME_MEMBER(NativeStringVector_DestroyStorage)},
    {EXE_ROW(fn::mixed::GlobalConfig_Construct), "auto_mixed", "GlobalConfig_Construct", GAME_MEMBER(GlobalConfig_Construct)},
    {EXE_ROW(fn::mixed::GlobalConfig_Destroy), "auto_mixed", "GlobalConfig_Destroy", GAME_MEMBER(GlobalConfig_Destroy)},
    {EXE_ROW(fn::mixed::VehicleClassRegistry_DestructSingletonBase), "auto_mixed", "VehicleClassRegistry_DestructSingletonBase", GAME_MEMBER(VehicleClassRegistry_DestructSingletonBase)},
    {EXE_ROW(fn::other::BSP_WideString_Destruct), "auto_mixed", "WideString_Destruct", GAME_MEMBER(WideString_Destruct)},
    {EXE_ROW(fn::cString::compareInsensitive), "auto_mixed", "CString_CompareInsensitive", GAME_REGISTERS(CString_CompareInsensitive)},
    {EXE_ROW(fn::shared::fn_439750), "auto_mixed", "function_439750", GAME_MEMBER(function_439750)},
};
extern "C" const x32::Fn k3a_004312B0 = GAME_MEMBER(GlobalConfigStringFields_Destroy); extern "C" void k3_004312B0(x32::Cpu& c) { k3a_004312B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00436430 = GAME_MEMBER(WideString_Destruct); extern "C" void k3_00436430(x32::Cpu& c) { k3a_00436430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00438E10 = GAME_REGISTERS(CString_CompareInsensitive); extern "C" void k3_00438E10(x32::Cpu& c) { k3a_00438E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042BE90 = GAME_MEMBER(Math_AbsFloatByRef_Provisional); extern "C" void k3_0042BE90(x32::Cpu& c) { k3a_0042BE90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
