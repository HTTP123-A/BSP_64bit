// xscript781f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript781f20e_types.h"

namespace game::xscript781f20e {
constexpr u32 kText_MovieCameraDeck = game::exe::var::text::MovieCameraDeck;   // "MovieCameraDeck"
constexpr u32 kText_MovieCameraOuter = game::exe::var::text::MovieCameraOuter;   // "MovieCameraOuter"
namespace exe {
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006EE960, game::exe::fn::other::fn_6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 function_781890(Word self, Word a1) { return callVia<s32>(k3_00781890, game::exe::fn::other::fn_781890, self, {a1}); }
}
}
