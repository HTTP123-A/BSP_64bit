// xrendercd7be0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xrendercd7be0_lc3_types.h"

namespace game::xrendercd7be0_lc3 {
constexpr u32 kFunction_HardwareVertexLayoutPool_StaticShutdown = 0xCE0CF0;
constexpr u32 kFunction_VertexDeclarationPool_StaticShutdown = 0xCE0CE0;
namespace exe {
inline s32 VertexDeclarationPool_Construct(Word self) { return call<s32>(0xB48480, self); }
inline s32 HardwareVertexLayoutPool_Construct(Word self) { return call<s32>(0xB486A0, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
