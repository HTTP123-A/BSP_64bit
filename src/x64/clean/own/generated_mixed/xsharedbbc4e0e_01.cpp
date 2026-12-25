// xsharedbbc4e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsharedbbc4e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedbbc4e0e {
namespace {
// BBC4E0
void ProceduralFactorySlot_DestroyAndClear(ProceduralFactorySlot* self) {
    auto* child_0 = self->field_0.get();
    if (child_0) {
        callVirtual(child_0, 0, {1});
        self->field_0.address = 0;
    }
}

// BBC520
void ProceduralFactoryTable_Destroy(ProceduralFactoryTable* self) {
    auto* child_C = self->field_C.get();
    if (child_C) {
        callVirtual(child_C, 0, {1});
        self->field_C.address = 0;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) {
        callVirtual(child_8, 0, {1});
        self->field_8.address = 0;
    }
    auto* child_4 = self->field_4.get();
    if (child_4) {
        callVirtual(child_4, 0, {1});
        self->field_4.address = 0;
    }
    auto* child_0 = self->field_0.get();
    if (child_0) {
        callVirtual(child_0, 0, {1});
        self->field_0.address = 0;
    }
}

// BBC5D0
void GlobalObject_Destroy_01090900() {
    auto* proceduralFactoryTable = g_1090900.get();
    if (proceduralFactoryTable) {
        exe::ProceduralFactoryTable_Destroy(proceduralFactoryTable);
        exe::free(proceduralFactoryTable);
    }
}

// BC6490
RefCountedRecord* function_BC6490(RefCountedRecord* self, u32 arg1) {
    self->slot08 = kTable_RefCountedRecord;
    exe::function_BC7A50(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// BC7A50
void function_BC7A50(RefCountedBase* self) {
    self->field_0 = kTable_RefCountedBase;
    exe::RefCounted_DestroyBase(self);
}

// BC7B80
RefCountedBase* function_BC7B80(RefCountedBase* self, u32 arg1) {
    self->field_0 = kTable_RefCountedBase;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// BCFCA0
void SingletonLifetime_Unregister(SingletonLifetime* self, s32 arg1) {
    if (arg1 != 0 && exe::PointerVector_Count(self) != 0u) {
        u32 value = 0u;
        do {
            checked::checkIndex<4>(self, value);
            auto* child_4 = self->field_4.get();
            if (*advance(child_4, s32(value * 4)) == arg1) {
                checked::checkIndex<4>(self, value);
                *advance(self->field_4, s32(value * 4)) = 0;
                return;
            }
            ++value;
        } while (value < exe::PointerVector_Count(self));
    }
}

// BD0C30
void SingletonLifetime_Register(SingletonLifetime* self, s32 arg1) {
    s32 local{};
    local = arg1;
    checked::checkIteratorRange(at<u32>(self, 4), at<u32>(self, 8));
    if (local != 0) exe::PointerVector_Append(self, &local);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::ProceduralFactorySlot_DestroyAndClear), "auto_mixed", "ProceduralFactorySlot_DestroyAndClear", GAME_MEMBER(ProceduralFactorySlot_DestroyAndClear)},
    {EXE_ROW(fn::other::BSP_ProceduralFactoryTable_Destroy), "auto_mixed", "ProceduralFactoryTable_Destroy", GAME_MEMBER(ProceduralFactoryTable_Destroy)},
    {EXE_ROW(fn::other::BSP_GlobalObject_Destroy_01090900), "auto_mixed", "GlobalObject_Destroy_01090900", GAME_STDCALL(GlobalObject_Destroy_01090900)},
    {EXE_ROW(fn::mixed::function_BC6490), "auto_mixed", "function_BC6490", GAME_MEMBER(function_BC6490)},
    {EXE_ROW(fn::shared::fn_BC7A50), "auto_mixed", "function_BC7A50", GAME_MEMBER(function_BC7A50)},
    {EXE_ROW(fn::mixed::function_BC7B80), "auto_mixed", "function_BC7B80", GAME_MEMBER(function_BC7B80)},
    {EXE_ROW(fn::shared::forgetSingleton), "auto_mixed", "SingletonLifetime_Unregister", GAME_MEMBER(SingletonLifetime_Unregister)},
    {EXE_ROW(fn::scene::endSingleton), "auto_mixed", "SingletonLifetime_Register", GAME_MEMBER(SingletonLifetime_Register)},
};
extern "C" const x32::Fn k3a_00BBC520 = GAME_MEMBER(ProceduralFactoryTable_Destroy); extern "C" void k3_00BBC520(x32::Cpu& c) { k3a_00BBC520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBC5D0 = GAME_STDCALL(GlobalObject_Destroy_01090900); extern "C" void k3_00BBC5D0(x32::Cpu& c) { k3a_00BBC5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7A50 = GAME_MEMBER(function_BC7A50); extern "C" void k3_00BC7A50(x32::Cpu& c) { k3a_00BC7A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCFCA0 = GAME_MEMBER(SingletonLifetime_Unregister); extern "C" void k3_00BCFCA0(x32::Cpu& c) { k3a_00BCFCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD0C30 = GAME_MEMBER(SingletonLifetime_Register); extern "C" void k3_00BD0C30(x32::Cpu& c) { k3a_00BD0C30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
