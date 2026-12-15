// xships963e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships963e00e_types.h"

namespace game::xships963e00e {
constexpr u32 kTable_VehicleClass = 0xD1AEBC;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1AEB8;   // table of functions
constexpr u32 kText_MSubmarine = 0xD1AE68;   // "MSubmarine"
namespace exe {
inline s32 ShipClass_ConstructBase(Word self) { return call<s32>(0x963380, self); }
}
}
