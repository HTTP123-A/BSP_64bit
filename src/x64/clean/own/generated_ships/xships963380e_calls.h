// xships963380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships963380e_types.h"

namespace game::xships963380e {
constexpr u32 kFunction_9560F0 = game::exe::fn::shared::fn_9560F0;
constexpr u32 kFunction_95B920 = game::exe::fn::shared::fn_95B920;
constexpr u32 kTable_ShipClass = game::exe::var::rdata::rdata_D1ACC4;   // table of functions
constexpr u32 kTable_ShipClass_ = game::exe::var::rdata::rdata_D1ACC0;   // table of functions
namespace exe {
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, game::exe::fn::other::BSP_VehicleClass_ConstructBase, self); }
}
}
