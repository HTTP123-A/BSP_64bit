// xships963cb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships963cb0e_types.h"

namespace game::xships963cb0e {
constexpr u32 kTable_VehicleClass = 0xD1ADBC;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1ADB8;   // table of functions
constexpr u32 kTable_VehicleClass__ = 0xD1ADF8;   // table of functions
constexpr u32 kTable_VehicleClass___ = 0xD1ADF4;   // table of functions
constexpr u32 kText_MCargo = 0xD1ADEC;   // "MCargo"
namespace exe {
inline s32 ShipClass_ConstructBase(Word self) { return callVia<s32>(k3_00963380, 0x963380, self); }
}
}
