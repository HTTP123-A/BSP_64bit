// xweapons547250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons547250e_types.h"

namespace game::xweapons547250e {

namespace exe {
inline Object_2* STL_IntSet_Find_N14(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_00546840, game::exe::fn::other::STL_IntSet_Find_N14_00546840, self, {a1, a2}); }
inline s32 RefCountedPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_005471B0, game::exe::fn::mountArray::resize, self, {a1}); }
}
}
