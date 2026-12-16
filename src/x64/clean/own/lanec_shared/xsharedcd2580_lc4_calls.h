// xsharedcd2580_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedcd2580_lc4_types.h"

namespace game::xsharedcd2580_lc4 {
constexpr u32 kFunction_CE0AA0 = game::exe::fn::shared::fn_CE0AA0;
namespace exe {
inline s32 GuiCurvePool_Construct(Word self) { return call<s32>(game::exe::fn::hud::BSP_GuiCurvePool_Construct, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
