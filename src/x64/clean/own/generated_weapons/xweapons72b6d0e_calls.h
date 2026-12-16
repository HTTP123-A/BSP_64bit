// xweapons72b6d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons72b6d0e_types.h"

namespace game::xweapons72b6d0e {
constexpr u32 kTable_GunBarrelTable = game::exe::var::rdata::rdata_CFDC0C;   // table of functions
namespace exe {
inline s32 NativeVector14_Reserve(Word self, Word a1) { return callVia<s32>(k3_0072A3B0, game::exe::fn::other::BSP_NativeVector14_Reserve_0072a3b0, self, {a1}); }
}
}
