// xscene8f4f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8f4f00e_types.h"

namespace game::xscene8f4f00e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CE7514;   // table of functions
constexpr u32 kText_M = game::exe::var::rdata::rdata_CE78BC;   // " &M"
namespace exe {
inline s32 EnumTable_ClearCEnums(Word self) { return callVia<s32>(k3_004D0760, game::exe::fn::other::BSP_EnumTable_ClearCEnums, self); }
}
}
