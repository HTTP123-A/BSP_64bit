// xsharedbf58d4_lc4_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbf58d4_lc4_types.h"

namespace game::xsharedbf58d4_lc4 {
inline s32& g_109DE1C = global<s32>(0x109DE1C);
namespace exe {
inline s32 function_BF66EF(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF66EF, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_BF8F12(Word a1, Word a2, Word a3) { return call<s32>(0xBF8F12, 0, {a1, a2, a3}); }
inline s32 function_BFE539(Word a1) { return call<s32>(0xBFE539, 0, {a1}); }
inline s32* unmatched() { return call<s32*>(0xBFFB8B, 0); }
}
}
