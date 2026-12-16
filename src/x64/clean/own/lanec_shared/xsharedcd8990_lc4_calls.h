// xsharedcd8990_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd8990_lc4_types.h"

namespace game::xsharedcd8990_lc4 {
constexpr u32 kFunction_CE0FD0 = game::exe::fn::shared::fn_CE0FD0;
namespace exe {
inline s32 WaterdropsPool_Construct(Word self) { return call<s32>(game::exe::fn::ocean::BSP_WaterdropsPool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
