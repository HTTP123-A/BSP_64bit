// xships963e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships963e00e_types.h"

namespace game::xships963e00e {
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D1AEBC;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D1AEB8;   // table of functions
constexpr u32 kText_MSubmarine = game::exe::var::text::MSubmarine;   // "MSubmarine"
namespace exe {
inline s32 ShipClass_ConstructBase(Word self) { return callVia<s32>(k3_00963380, game::exe::fn::shipClass::construct, self); }
}
}
