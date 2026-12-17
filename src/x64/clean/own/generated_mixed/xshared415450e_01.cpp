// xshared415450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared415450e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared415450e {
namespace {
// 415450
s32 function_415450(Object_1* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 415510
float Math_MinFloatByRef(Math* self, float* b) {
    const float x_0 = self->field_0;
    const float b2 = *b;
    if (!(b2 > x_0)) return b2;
    return x_0;
}

// 415550
float Math_MaxFloatByRef(Math* self, float* b) {
    const float x_0 = self->field_0;
    const float b2 = *b;
    if (!(x_0 > b2)) return b2;
    return x_0;
}

// 415680
RefCountedHandle* RefCountedHandle_InitializeSlot(RefCountedHandle* self) {
    self->field_0 = 0;
    return self;
}

// 415690
void Math_ClampInPlace(Math* self, float* low, float* high) {
    const float x_0 = self->field_0;
    const float low2 = *low;
    if (low2 > x_0) {
        self->field_0 = low2;
        return;
    }
    const float high2 = *high;
    if (!(x_0 > high2)) {
        self->field_0 = x_0;
        return;
    }
    self->field_0 = high2;
}

// 415870
s32 function_415870(Object_4* self) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0) return self->field_C - value_8 >> 2;
    return 0;
}

// 418280
void GameSettings_DestructSingletonBase(GameSettings* self) {
    g_F8753C = 0;
    self->language = kText_A;
}

// 41CC80
void CriticalSection_DestroyOwned(CriticalSection* self) {
    auto* child_0 = self->field_0.get();
    if (child_0) {
        if (child_0->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --child_0->field_18;
                call(u32(global_CE2210), 0, {child_0});
            } while (child_0->field_18 > 0);
        }
        call(imported(kImport_DeleteCriticalSection), 0, {child_0});
        exe::free(child_0);
        self->field_0.address = 0;
    }
}

// 41E780
void NativeStringAt4_DestroyStorage(s32 value) {
    as<String>(pointer<void>(value + 4))->destroy();
}

// 420660
void CountedPtrArrayAt30_Destroy(CountedPtrArrayAt30* self) {
    auto* countedPtrArray = &self->field_30;
    exe::CountedPtrArray_Resize(countedPtrArray, 0);
    exe::free_BF6989(countedPtrArray->field_0);
}

// 420B60
s32 function_420B60(Object_10* self, u32, u32 arg2, u32 arg3, Object_11* object) {
    Object_12 local{};
    local.field_0 = object->field_0;
    const s32 value_4 = self->field_4;
    local.field_4 = object->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 3) : 0u;
    if (arg3 == 0u) return value_4;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
    if (u32(s32(maxItems(8)) - value2) < arg3) exe::function_41FD60();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - s32(arg2) >> 3) >= arg3) {
            const s32 value4 = arg3 * 8;
            const u32 value5 = value_8 - value4;
            self->field_8 = exe::function_41F4B0(self, value5, value_8, value_8);
            exe::STL_Pod8Range_CopyBackward(arg2, value5, value_8);
            const s32 fill = exe::STL_Pod8Range_Fill(arg2, value4 + s32(arg2), &local);
            return fill;
        }
        const s32 value6 = arg3 * 8;
        exe::function_41F4B0(self, arg2, value_8, value6 + s32(arg2));
        const s32 value_82 = self->field_8;
        exe::function_41E2D0(self, value_82, s32(arg3) - (value_82 - s32(arg2) >> 3), &local);
        self->field_8 += value6;
        return exe::STL_Pod8Range_Fill(arg2, self->field_8 - value6, &local);
    }
    const s32 value7 = value >> 1;
    u32 value8 = u32(s32(maxItems(8)) - value7) >= value ? u32(s32(value) + value7) : 0u;
    const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
    if (value8 < u32(value9 + s32(arg3))) {
        const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        value8 = value10 + s32(arg3);
    }
    const s32 result = exe::STL_allocate_8B(value8);
    const s32 value_42 = self->field_4;
    local.field_8 = 0;
    const s32 result2 = exe::function_41E2D0(self, exe::STL_Pod8Range_UninitializedCopy(value_42, arg2, result, self, arg3, at<s32>(&local, 8)), arg3, &local);
    exe::STL_Pod8Range_UninitializedCopy(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    const s32 value11 = value_43 != 0 ? self->field_8 - value_43 >> 3 : 0;
    const s32 value12 = s32(arg3) + value11;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(value8 * 8);
    self->field_8 = result + value12 * 8;
    self->field_4 = result;
    return result;
}

// 4214E0
Object_13* function_4214E0(Object_13* self) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_415450), "auto_mixed", "function_415450", GAME_MEMBER(function_415450)},
    {EXE_ROW(fn::other::BSP_Math_MinFloatByRef), "auto_mixed", "Math_MinFloatByRef", GAME_REGISTERS(Math_MinFloatByRef)},
    {EXE_ROW(fn::other::BSP_Math_MaxFloatByRef), "auto_mixed", "Math_MaxFloatByRef", GAME_REGISTERS(Math_MaxFloatByRef)},
    {EXE_ROW(fn::app::BSP_RefCountedHandle_InitializeSlot), "auto_mixed", "RefCountedHandle_InitializeSlot", GAME_MEMBER(RefCountedHandle_InitializeSlot)},
    {EXE_ROW(fn::other::BSP_Math_ClampInPlace), "auto_mixed", "Math_ClampInPlace", GAME_REGISTERS(Math_ClampInPlace)},
    {EXE_ROW(fn::script::pathPointCountCall), "auto_mixed", "function_415870", GAME_MEMBER(function_415870)},
    {EXE_ROW(fn::mixed::GameSettings_DestructSingletonBase), "auto_mixed", "GameSettings_DestructSingletonBase", GAME_MEMBER(GameSettings_DestructSingletonBase)},
    {EXE_ROW(fn::effects::endLock), "auto_mixed", "CriticalSection_DestroyOwned", GAME_MEMBER(CriticalSection_DestroyOwned)},
    {EXE_ROW(fn::mixed::NativeStringAt4_DestroyStorage), "auto_mixed", "NativeStringAt4_DestroyStorage", GAME_MEMBER(NativeStringAt4_DestroyStorage)},
    {EXE_ROW(fn::mixed::CountedPtrArrayAt30_Destroy), "auto_mixed", "CountedPtrArrayAt30_Destroy", GAME_MEMBER(CountedPtrArrayAt30_Destroy)},
    {EXE_ROW(fn::shared::fn_420B60), "auto_mixed", "function_420B60", GAME_MEMBER(function_420B60)},
    {EXE_ROW(fn::shared::fn_4214E0), "auto_mixed", "function_4214E0", GAME_MEMBER(function_4214E0)},
};
extern "C" const x32::Fn k3a_00415510 = GAME_REGISTERS(Math_MinFloatByRef); extern "C" void k3_00415510(x32::Cpu& c) { k3a_00415510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415550 = GAME_REGISTERS(Math_MaxFloatByRef); extern "C" void k3_00415550(x32::Cpu& c) { k3a_00415550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041CC80 = GAME_MEMBER(CriticalSection_DestroyOwned); extern "C" void k3_0041CC80(x32::Cpu& c) { k3a_0041CC80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00420B60 = GAME_MEMBER(function_420B60); extern "C" void k3_00420B60(x32::Cpu& c) { k3a_00420B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415450 = GAME_MEMBER(function_415450); extern "C" void k3_00415450(x32::Cpu& c) { k3a_00415450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415690 = GAME_REGISTERS(Math_ClampInPlace); extern "C" void k3_00415690(x32::Cpu& c) { k3a_00415690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00415870 = GAME_MEMBER(function_415870); extern "C" void k3_00415870(x32::Cpu& c) { k3a_00415870(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
