// xsharedce1080_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedce1080_lc4_types.h"

namespace game::xsharedce1080_lc4 {
constexpr u32 kFunction_LegacySboString_Destroy = game::exe::fn::other::BSP_LegacySboString_Destroy;
namespace exe {
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
}
}
