// xphysicsc4f140_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc4f140_lc2_types.h"

namespace game::xphysicsc4f140_lc2 {

namespace exe {
inline float Math_AbsFloat(Word a1) { return callFloat(0x401170, 0, {a1}); }
inline float Math_SqrtFloat(Word a1) { return callFloat(0x4011D0, 0, {a1}); }
}
}
