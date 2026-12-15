// xscript8882d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript8882d0e_types.h"

namespace game::xscript8882d0e {
constexpr u32 kTable_MissionLuaHost = 0xD0E7A8;   // table of functions
namespace exe {
inline s32 STL_GameList_AllocateHead() { return call<s32>(0x884830, 0); }
}
}
