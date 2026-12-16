// xphysics40f910_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics40f910_lc3_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xphysics40f910_lc3 {
namespace {
// 40F910
s32 Mit_PoolAllocator_20_128_Construct() {
    auto* object_1 = g_E188B4.get();
    g_109ED2C.address = 0;
    g_109ED30.address = addressOf(object_1);
    if (object_1) object_1->field_4.address = addressOf(pointer<Object_2>(game::exe::var::data::data_109ED28));
    g_E188B4.address = addressOf(pointer<Object_1>(game::exe::var::data::data_109ED28));
    g_109ED28 = kTable___cPoolAllocator__0BE__0IA;
    call(imported(kImport_InitializeCriticalSection), 0, {game::exe::var::data::data_109ED34});
    g_109ED4C = 0;
    g_109ED50.address = 0;
    g_109ED54 = 0u;
    g_109ED5C = -1;
    g_109ED58 = 32;
    auto* new_ = exe::operator_new(128);
    auto* p = new_;
    for (u32 i = 0u; i < g_109ED54; ++i) {
        if (p) p[i] = g_109ED50.get()[i];
    }
    auto* global_109ED50 = g_109ED50.get();
    if (global_109ED50) exe::free(global_109ED50);
    g_109ED50.address = addressOf(new_);
    return s32(game::exe::var::data::data_109ED28);
}

// 40FA10
Object_2* Mit_PoolAllocator_20_128_DestroyGlobal() {
    g_109ED28 = kTable___cPoolAllocator__0BE__0IA;
    for (u32 i = 0u; i < g_109ED54; ++i) exe::free_BF65AC(g_109ED50.get()[i]);
    auto* global_109ED50 = g_109ED50.get();
    if (global_109ED50) exe::free(global_109ED50);
    if (g_109ED4C > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --g_109ED4C;
            call(u32(global_CE2210), 0, {game::exe::var::data::data_109ED34});
        } while (g_109ED4C > 0);
    }
    call(imported(kImport_DeleteCriticalSection), 0, {game::exe::var::data::data_109ED34});
    auto* object_2 = g_109ED2C.get();
    g_109ED28 = kTable_allocator_list_elem_Mit;
    Object_1* object_1{};
    if (!object_2) {
        object_1 = g_109ED30.get();
        g_E188B4.address = addressOf(object_1);
    }
    else {
        object_2->field_8.address = g_109ED30.address;
        object_1 = g_109ED30.get();
        object_2 = g_109ED2C.get();
    }
    if (object_1) object_1->field_4.address = addressOf(object_2);
    return object_2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::Mit_PoolAllocator_20_128_Construct_0040F910), "lanec_physics", "Mit_PoolAllocator_20_128_Construct", GAME_STDCALL(Mit_PoolAllocator_20_128_Construct)},
    {EXE_ROW(fn::other::Mit_PoolAllocator_20_128_DestroyGlobal_0040FA10), "lanec_physics", "Mit_PoolAllocator_20_128_DestroyGlobal", GAME_STDCALL(Mit_PoolAllocator_20_128_DestroyGlobal)},
};
extern "C" const x32::Fn k3a_0040F910 = GAME_STDCALL(Mit_PoolAllocator_20_128_Construct); extern "C" void k3_0040F910(x32::Cpu& c) { k3a_0040F910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0040FA10 = GAME_STDCALL(Mit_PoolAllocator_20_128_DestroyGlobal); extern "C" void k3_0040FA10(x32::Cpu& c) { k3a_0040FA10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
