// xmenucd73d0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmenucd73d0_lc3_types.h"

namespace game::xmenucd73d0_lc3 {
constexpr u32 kFunction_GuiObjectPool_DestroyGlobal = game::exe::fn::hud::BSP_GuiObjectPool_DestroyGlobal;
namespace exe {
inline s32 GuiObjectPool_Initialize(Word self) { return call<s32>(game::exe::fn::hud::BSP_GuiObjectPool_Initialize, self); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
}
