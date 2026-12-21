// xnetworka3e510e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "identity_types.h"

namespace game::xnetworka3e510e {
namespace exe {
inline s32 XUserGetSigninInfo(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D560, game::exe::fn::other::XUserGetSigninInfo, 0, {a1, a2, a3}); }
}
}
