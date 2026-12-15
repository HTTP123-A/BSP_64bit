// xrendercd7c40_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrendercd7c40_lc3_types.h"

namespace game::xrendercd7c40_lc3 {
constexpr u32 kFunction_LogicalVertexBufferPool_StaticShutdown = 0xCE0D20;
constexpr u32 kFunction_PhysicalVertexBufferPool_StaticShutdown = 0xCE0D10;
namespace exe {
inline s32 PhysicalBufferPool_Construct(Word self) { return call<s32>(0xB4AB80, self); }
inline s32 LogicalVertexBufferPool_Construct(Word self) { return call<s32>(0xB4ADA0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
