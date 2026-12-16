// xsharedcd87a0_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd87a0_lc4_types.h"

namespace game::xsharedcd87a0_lc4 {
constexpr u32 kFunction_CE0F50 = game::exe::fn::shared::fn_CE0F50;
constexpr u32 kFunction_CE0F60 = game::exe::fn::shared::fn_CE0F60;
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
