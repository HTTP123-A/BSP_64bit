// xshipsc5df30_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshipsc5df30_lc2_types.h"

namespace game::xshipsc5df30_lc2 {

namespace exe {
inline s32 DYN_ConvexHull_Replace(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C5DEB0, game::exe::fn::ships::DYN_ConvexHull_Replace_00C5DEB0, self, {a1, a2}); }
}
}
