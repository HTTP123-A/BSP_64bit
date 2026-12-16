// xsharedbccda0_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xsharedbccda0_lc3_types.h"

namespace game::xsharedbccda0_lc3 {

namespace exe {
inline s32 malloc(Word a1) { return call<s32>(game::exe::fn::shared::malloc, 0, {a1}); }
}
}
