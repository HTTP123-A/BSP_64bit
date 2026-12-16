// xshared4407e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared4407e0e_types.h"

namespace game::xshared4407e0e {
constexpr u32 kTable_DialogCommandHidePanel = game::exe::var::rdata::rdata_CE4940;   // table of functions
constexpr u32 kTable_Win32FileWriter = game::exe::var::rdata::rdata_CE4DFC;   // table of functions
constexpr u32 kText_MCatapult = game::exe::var::text::MCatapult;   // "MCatapult"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0045A120, game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, self, {a1, a2, a3, a4}); }
}
}
