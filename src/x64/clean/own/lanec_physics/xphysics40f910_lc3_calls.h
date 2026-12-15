// xphysics40f910_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysics40f910_lc3_types.h"

namespace game::xphysics40f910_lc3 {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_InitializeCriticalSection = 0xCE220C;   // import
constexpr u32 kTable___cPoolAllocator__0BE__0IA = 0xD7A1E4;   // table of functions
constexpr u32 kTable_allocator_list_elem_Mit = 0xD7A0C0;   // table of functions
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline Ref<Object_1>& g_E188B4 = global<Ref<Object_1>>(0xE188B4);
inline s32& g_109ED28 = global<s32>(0x109ED28);
inline Ref<Object_2>& g_109ED2C = global<Ref<Object_2>>(0x109ED2C);
inline Ref<Object_1>& g_109ED30 = global<Ref<Object_1>>(0x109ED30);
inline s32& g_109ED4C = global<s32>(0x109ED4C);
inline Ref<s32>& g_109ED50 = global<Ref<s32>>(0x109ED50);
inline u32& g_109ED54 = global<u32>(0x109ED54);
inline s32& g_109ED58 = global<s32>(0x109ED58);
inline s32& g_109ED5C = global<s32>(0x109ED5C);
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
