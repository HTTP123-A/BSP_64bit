// xships4a4520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4a4520e_types.h"

namespace game::xships4a4520e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_49CD60(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049CD60, game::exe::fn::ships::fn_49CD60, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN_VectorElements(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0049F360, game::exe::fn::other::STL_Vector_InsertN_VectorElements_0049F360, self, {a1, a2, a3, a4}); }
}
}
