// xsharedcd89b0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd89b0_lc4_types.h"

namespace game::xsharedcd89b0_lc4 {
constexpr u32 kFunction_CE0FE0 = 0xCE0FE0;
constexpr u32 kFunction_CE0FF0 = 0xCE0FF0;
namespace exe {
inline s32 CloudRenderModelPool_Construct(Word self) { return call<s32>(0xBC5220, self); }
inline s32 CloudPlaneModelPool_Construct(Word self) { return call<s32>(0xBC5D90, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
}
}
