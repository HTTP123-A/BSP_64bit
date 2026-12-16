// xsound93f590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsound93f590e_types.h"

namespace game::xsound93f590e {

namespace exe {
inline Object_2* operator_new(Word a1) { return call<Object_2*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 array12_reserve(Word self, Word a1) { return callVia<s32>(k3_0093F590, game::exe::fn::other::array12_reserve_0093f590, self, {a1}); }
}
}
