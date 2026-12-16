// xoceanbf0df0_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xoceanbf0df0_lc2_types.h"

namespace game::xoceanbf0df0_lc2 {
inline s32& g_0 = global<s32>(0x0);
namespace exe {
inline s32 RandomState_Refill(Word self) { return call<s32>(game::exe::fn::other::BSP_RandomState_Refill, self); }
}
}
