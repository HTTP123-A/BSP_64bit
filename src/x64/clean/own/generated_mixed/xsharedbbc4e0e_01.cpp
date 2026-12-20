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

// BD11F0
// to polish: 10 places without a name
void* GameAllocator_AllocateBlock(GameAllocator* self, s32 arg1) {
    if (arg1 != 0) return pointer<void>(exe::malloc(arg1));
    auto* object = &self->field_B89A98;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    const s32 value = arg1 * 4 + 0x200204;
    const s32 value2 = at<s32>(self, arg1 * 4 + 0x200004);
    if (value2 == s32((at<s32>(self, value + 4) + 1) & 0x7FFFFu)) {
        const s32 value_B89A94 = self->field_B89A94;
        self->field_B89A94 = s32((arg1 + 3) & 0xFFFFFFFCu) + value_B89A94;
        --object->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {object});
        return as<void>(&self->items_200414[value_B89A94]);
    }
    --self->items_200204[130];
    const s32 value3 = at<s32>(self, value + 4);
    void* p = pointer<void>(at<s32>(self, value3 * 4 + 4));
    at<s32>(self, value + 4) = (value3 - 1) & 0x7FFFFu;
    --object->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object});
    return p;
}

// BD13A0
void GameAllocator_PushFreeBlock(GameAllocator* self, s32* to, s32 arg2) {
    s32 to2 = *to;
    const s32 value = (self->items_200204[arg2] + 1) & 0x7FFFFu;
    self->items_200204[arg2] = value;
    s32 value2 = (arg2 + 1) % 129;
    if (value2 == arg2) {
        value2 = arg2;
    }
    else {
        s32 value3 = arg2;
        bool leave{};
        for (;;) {
            const s32 value_200000 = self->items_200000[value2];
            leave = false;
            if (self->items_200204[value3] != value_200000) break;
            if (value_200000 != s32((self->items_200204[value2] + 1) & 0x7FFFFu)) {
                const s32 value_0 = self->items_0[value_200000];
                self->items_0[value_200000] = to2;
                to2 = value_0;
            }
            const s32 value4 = (self->items_200000[value2] + 1) & 0x7FFFFu;
            self->items_200000[value2] = value4;
            const s32 value5 = (self->items_200204[value2] + 1) & 0x7FFFFu;
            self->items_200204[value2] = value5;
            const s32 value6 = (value2 + 1) % 129;
            if (value6 == arg2) {
                leave = true;
                break;
            }
            value3 = value2;
            value2 = value6;
        }
        if (!leave) value2 = value3;
    }
    self->items_0[self->items_200204[value2]] = to2;
    ++self->items_200204[129];
    const s32 value_200204 = self->items_200204[129];
    if (value_200204 > self->items_200204[130]) self->items_200204[130] = value_200204;
}

// BD15D0
void GameAllocator_Destroy(GameAllocator* self) {
    self->items_0[0] = kTable_GameAllocator;
    auto* object = &self->field_B89A98;
    g_1090AA4 = 1;
    if (object->field_18 > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --object->field_18;
            call(u32(global_CE2210), 0, {object});
        } while (object->field_18 > 0);
    }
    call(imported(kImport_DeleteCriticalSection), 0, {object});
    g_1090AAC = 0;
    self->items_0[0] = kText_A;
}

// BD1680
s32 GameAllocator_GetSingleton() {
    const s32 global_1090AAC = g_1090AAC;
    if (global_1090AAC != 0) return global_1090AAC;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (g_1090AAC == 0) {
        auto* allocate2 = as<GameAllocator>(allocate(0xB89AB4u));
        s32 construct{};
        if (!allocate2) {
            construct = 0;
        }
        else {
            construct = exe::GameAllocator_Construct(allocate2);
        }
        g_1090AAC = construct;
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_1090AAC);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    const s32 global_1090AAC2 = g_1090AAC;
    return global_1090AAC2;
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
    {EXE_ROW(fn::other::BSP_GameAllocator_AllocateBlock), "auto_mixed", "GameAllocator_AllocateBlock", GAME_MEMBER(GameAllocator_AllocateBlock)},
    {EXE_ROW(fn::other::BSP_GameAllocator_PushFreeBlock), "auto_mixed", "GameAllocator_PushFreeBlock", GAME_MEMBER(GameAllocator_PushFreeBlock)},
    {EXE_ROW(fn::mixed::GameAllocator_Destroy), "auto_mixed", "GameAllocator_Destroy", GAME_MEMBER(GameAllocator_Destroy)},
    {EXE_ROW(fn::app::BSP_GameAllocator_GetSingleton), "auto_mixed", "GameAllocator_GetSingleton", GAME_STDCALL(GameAllocator_GetSingleton)},
};
extern "C" const x32::Fn k3a_00BBC520 = GAME_MEMBER(ProceduralFactoryTable_Destroy); extern "C" void k3_00BBC520(x32::Cpu& c) { k3a_00BBC520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBC5D0 = GAME_STDCALL(GlobalObject_Destroy_01090900); extern "C" void k3_00BBC5D0(x32::Cpu& c) { k3a_00BBC5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC7A50 = GAME_MEMBER(function_BC7A50); extern "C" void k3_00BC7A50(x32::Cpu& c) { k3a_00BC7A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCFCA0 = GAME_MEMBER(SingletonLifetime_Unregister); extern "C" void k3_00BCFCA0(x32::Cpu& c) { k3a_00BCFCA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD0C30 = GAME_MEMBER(SingletonLifetime_Register); extern "C" void k3_00BD0C30(x32::Cpu& c) { k3a_00BD0C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD11F0 = GAME_MEMBER(GameAllocator_AllocateBlock); extern "C" void k3_00BD11F0(x32::Cpu& c) { k3a_00BD11F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD1680 = GAME_STDCALL(GameAllocator_GetSingleton); extern "C" void k3_00BD1680(x32::Cpu& c) { k3a_00BD1680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BD13A0 = GAME_MEMBER(GameAllocator_PushFreeBlock); extern "C" void k3_00BD13A0(x32::Cpu& c) { k3a_00BD13A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
