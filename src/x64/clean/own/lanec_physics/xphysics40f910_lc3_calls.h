// xphysics40f910_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysics40f910_lc3_types.h"

namespace game::xphysics40f910_lc3 {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_InitializeCriticalSection = game::exe::var::scene::startLock;   // import
constexpr u32 kTable___cPoolAllocator__0BE__0IA = game::exe::var::rdata::rdata_D7A1E4;   // table of functions
constexpr u32 kTable_allocator_list_elem_Mit = game::exe::var::scene::poolBase;   // table of functions
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline Ref<Object_1>& g_E188B4 = global<Ref<Object_1>>(game::exe::var::scene::newestPool);
inline s32& g_109ED28 = global<s32>(game::exe::var::data::data_109ED28);
inline Ref<Object_2>& g_109ED2C = global<Ref<Object_2>>(game::exe::var::data::data_109ED2C);
inline Ref<Object_1>& g_109ED30 = global<Ref<Object_1>>(game::exe::var::data::data_109ED30);
inline s32& g_109ED4C = global<s32>(game::exe::var::data::data_109ED4C);
inline Ref<s32>& g_109ED50 = global<Ref<s32>>(game::exe::var::data::data_109ED50);
inline u32& g_109ED54 = global<u32>(game::exe::var::data::data_109ED54);
inline s32& g_109ED58 = global<s32>(game::exe::var::data::data_109ED58);
inline s32& g_109ED5C = global<s32>(game::exe::var::data::data_109ED5C);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
