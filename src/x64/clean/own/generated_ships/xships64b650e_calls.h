// xships64b650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships64b650e_types.h"

namespace game::xships64b650e {
constexpr u32 kTable_ShipCaptainCamera = game::exe::var::rdata::rdata_CF5CCC;   // table of functions
constexpr u32 kTable_ShipCaptainCamera_ = game::exe::var::rdata::rdata_CF5CC4;   // table of functions
constexpr u32 kTable_ShipCaptainCamera__ = game::exe::var::rdata::rdata_CF5CAC;   // table of functions
constexpr u32 kText_PTBoat = game::exe::var::text::PTBoat;   // "PTBoat"
constexpr u32 kText_ShipCaptain = game::exe::var::text::ShipCaptain;   // "ShipCaptain"
namespace exe {
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, game::exe::fn::ships::BSP_ShipCamera_ConstructBase, self); }
}
}
