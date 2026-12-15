// xphysics4062f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysics4062f0_types.h"

namespace game::xphysics4062f0 {
constexpr u32 kTable_Shape_Dyn = 0xD7A04C;   // table of functions
constexpr u32 kTable_Task_Dyn = 0xD7A080;   // table of functions
constexpr u32 kTable_logic_error_std = 0xD69248;   // table of functions
constexpr u32 kText_P8 = 0xD7A090;   // "P8@"
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_13* malloc(Word a1) { return call<Object_13*>(0xBF9F1A, 0, {a1}); }
}
}
