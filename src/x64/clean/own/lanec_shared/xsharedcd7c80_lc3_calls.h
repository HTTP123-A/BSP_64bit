// xsharedcd7c80_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd7c80_lc3_types.h"

namespace game::xsharedcd7c80_lc3 {
constexpr u32 kFunction_LogicalIndexBufferPool_StaticShutdown = 0xCE0D30;
constexpr u32 kFunction_Static_DestroyHardwareLayoutPool = 0xCE0D40;
namespace exe {
inline s32 LogicalIndexBufferPool_Construct(Word self) { return call<s32>(0xB4AFC0, self); }
inline s32 HardwareVertexLayoutPool_Initialize(Word self) { return call<s32>(0xB604D0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
