// xships939f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships939f20e_types.h"

namespace game::xships939f20e {
constexpr u32 kTable_UnitController = game::exe::var::rdata::rdata_D196F0;   // table of functions
constexpr u32 kTable_UnitController_ = game::exe::var::rdata::rdata_D196F4;   // table of functions
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 UnitController_Construct(Word self, Word a1) { return callVia<s32>(k3_00939CB0, game::exe::fn::unitLife::shipBody, self, {a1}); }
inline Object_2* named_row_find(Word self, Word edx_, Word a1) { return callRegistersVia<Object_2*>(k3_0093A8B0, game::exe::fn::other::named_row_find_0093a8b0, self, edx_, {a1}); }
}
}
