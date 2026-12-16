// xscript8882d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8882d0e_types.h"

namespace game::xscript8882d0e {
constexpr u32 kTable_MissionLuaHost = game::exe::var::rdata::rdata_D0E7A8;   // table of functions
namespace exe {
inline s32 STL_GameList_AllocateHead() { return callVia<s32>(k3_00884830, game::exe::fn::other::STL_GameList_AllocateHead_00884830, 0); }
}
}
