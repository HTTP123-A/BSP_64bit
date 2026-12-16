// xships749000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships749000e_types.h"

namespace game::xships749000e {
constexpr u32 kTable_VehicleClassCFF790 = game::exe::var::rdata::rdata_CFF790;   // table of functions
constexpr u32 kTable_VehicleClassCFF790_ = game::exe::var::rdata::rdata_CFF78C;   // table of functions
constexpr u32 kText_MLandFort = game::exe::var::text::MLandFort;   // "MLandFort"
namespace exe {
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, game::exe::fn::other::BSP_VehicleClass_ConstructBase, self); }
}
}
