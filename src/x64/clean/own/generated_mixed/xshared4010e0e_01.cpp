// xshared4010e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4010e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4010e0e {
namespace {
// 4010E0
void Unwind_004010e0(Bad_alloc_std* self) {
    self->field_0 = kTable_bad_alloc_std;
    exe::AllocatorExceptionBase_Cleanup(self);
}

// 4010F0
Bad_alloc_std* function_4010F0(Bad_alloc_std* self, u32 arg1) {
    self->field_0 = kTable_bad_alloc_std;
    exe::AllocatorExceptionBase_Cleanup(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 401130
void function_401130() {

}

// 402F70
s32 RecursiveCriticalSection_Destroy(RecursiveCriticalSection* self) {
    if (self->field_18 > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --self->field_18;
            call(u32(global_CE2210), 0, {self});
        } while (self->field_18 > 0);
    }
    return call<s32>(imported(kImport_DeleteCriticalSection), 0, {self});
}

// 403610
Shape_Dyn* function_403610(Shape_Dyn* self, u32 arg1) {
    self->field_0 = kTable_Shape_Dyn;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 403970
Object_6* AllocatorListElement_UnlinkBase(AllocatorListElement* self) {
    auto* child_4 = self->field_4.get();
    self->nativeVtable00 = kTable_allocator_list_elem_Mit;
    if (!child_4) {
        g_E188B4.address = self->field_8.address;
    }
    else {
        child_4->field_8.address = self->field_8.address;
    }
    auto* child_8 = self->field_8.get();
    if (child_8) child_8->field_4.address = self->field_4.address;
    return child_8;
}

// 407590
s32 Mit_PoolAllocator_36_128_Construct() {
    auto* object_6 = g_E188B4.get();
    g_109EA10.address = 0;
    g_109EA14.address = addressOf(object_6);
    if (object_6) object_6->field_4.address = addressOf(pointer<Object_5>(game::exe::var::data::data_109EA0C));
    g_E188B4.address = addressOf(pointer<Object_6>(game::exe::var::data::data_109EA0C));
    g_109EA0C = kText_Pw;
    call(imported(kImport_InitializeCriticalSection), 0, {game::exe::var::data::data_109EA18});
    g_109EA30 = 0;
    g_109EA34.address = 0;
    g_109EA38 = 0u;
    g_109EA40 = -1;
    g_109EA3C = 32;
    auto* new_ = exe::operator_new(128);
    auto* p = new_;
    for (u32 i = 0u; i < g_109EA38; ++i) {
        if (p) p[i] = g_109EA34.get()[i];
    }
    auto* global_109EA34 = g_109EA34.get();
    if (global_109EA34) exe::free_BF6989(global_109EA34);
    g_109EA34.address = addressOf(new_);
    return s32(game::exe::var::data::data_109EA0C);
}

// 407690
Object_5* Mit_PoolAllocator_36_128_DestroyGlobal() {
    g_109EA0C = kText_Pw;
    for (u32 i = 0u; i < g_109EA38; ++i) exe::free(g_109EA34.get()[i]);
    auto* global_109EA34 = g_109EA34.get();
    if (global_109EA34) exe::free_BF6989(global_109EA34);
    if (g_109EA30 > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --g_109EA30;
            call(u32(global_CE2210), 0, {game::exe::var::data::data_109EA18});
        } while (g_109EA30 > 0);
    }
    call(imported(kImport_DeleteCriticalSection), 0, {game::exe::var::data::data_109EA18});
    auto* object_5 = g_109EA10.get();
    g_109EA0C = kTable_allocator_list_elem_Mit;
    Object_6* object_6{};
    if (!object_5) {
        object_6 = g_109EA14.get();
        g_E188B4.address = addressOf(object_6);
    }
    else {
        object_5->field_8.address = g_109EA14.address;
        object_6 = g_109EA14.get();
        object_5 = g_109EA10.get();
    }
    if (object_6) object_6->field_4.address = addressOf(object_5);
    return object_5;
}

// 407750
// to polish: 7 places without a name
s32 Mit_0IA_0CE_cPoolAllocator_vslot0(Mit* self) {
    u32 value = 0u;
    s32 value2{};
    while (value < self->field_2C) {
        Object_11* object = pointer<Object_11>(at<s32>(self->field_28, s32(value) * 4));
        if (object->field_1500 == 128) {
            exe::free(object);
            auto* child_28 = self->field_28.get();
            at<s32>(child_28, s32(value) * 4) = at<s32>(child_28, s32(self->field_2C) * 4 + -4);
            --self->field_2C;
            if (value < self->field_2C) {
                Object_12* object2 = pointer<Object_12>(at<s32>(self->field_28, s32(value) * 4) + 36);
                s32 value3 = 128;
                for (;;) {
                    object2->field_0 = value;
                    object2 = advance(object2, 40);
                    value2 = value3 - 1;
                    if (value3 == 1) break;
                    value3 = value2;
                }
            }
            --value;
        }
        ++value;
    }
    self->field_34 = -1;
    if (self->field_2C == 0u) return 0;
    auto* child_282 = self->field_28.get();
    s32 value4 = 0;
    for (;;) {
        if (child_282->items_0[0]->field_1500 != 0) {
            self->field_34 = value4;
            return value4;
        }
        ++value4;
        child_282 = advance(child_282, 4);
        if (u32(value4) >= self->field_2C) return value4;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::Unwind_004010e0), "auto_mixed", "Unwind_004010e0", GAME_MEMBER(Unwind_004010e0)},
    {EXE_ROW(fn::mixed::function_4010F0), "auto_mixed", "function_4010F0", GAME_MEMBER(function_4010F0)},
    {EXE_ROW(fn::mixed::function_401130), "auto_mixed", "function_401130", GAME_STDCALL(function_401130)},
    {EXE_ROW(fn::mixed::RecursiveCriticalSection_Destroy), "auto_mixed", "RecursiveCriticalSection_Destroy", GAME_MEMBER(RecursiveCriticalSection_Destroy)},
    {EXE_ROW(fn::mixed::function_403610), "auto_mixed", "function_403610", GAME_MEMBER(function_403610)},
    {EXE_ROW(fn::mixed::AllocatorListElement_UnlinkBase), "auto_mixed", "AllocatorListElement_UnlinkBase", GAME_MEMBER(AllocatorListElement_UnlinkBase)},
    {EXE_ROW(fn::other::Mit_PoolAllocator_36_128_Construct_00407590), "auto_mixed", "Mit_PoolAllocator_36_128_Construct", GAME_STDCALL(Mit_PoolAllocator_36_128_Construct)},
    {EXE_ROW(fn::other::Mit_PoolAllocator_36_128_DestroyGlobal_00407690), "auto_mixed", "Mit_PoolAllocator_36_128_DestroyGlobal", GAME_STDCALL(Mit_PoolAllocator_36_128_DestroyGlobal)},
    {EXE_ROW(fn::mixed::Mit_0IA_0CE_cPoolAllocator_vslot0), "auto_mixed", "Mit_0IA_0CE_cPoolAllocator_vslot0", GAME_MEMBER(Mit_0IA_0CE_cPoolAllocator_vslot0)},
};
extern "C" const x32::Fn k3a_00407590 = GAME_STDCALL(Mit_PoolAllocator_36_128_Construct); extern "C" void k3_00407590(x32::Cpu& c) { k3a_00407590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00407690 = GAME_STDCALL(Mit_PoolAllocator_36_128_DestroyGlobal); extern "C" void k3_00407690(x32::Cpu& c) { k3a_00407690(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
