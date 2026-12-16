// xscript951af0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript951af0e_types.h"

namespace game::xscript951af0e {
constexpr u32 kTable_VehicleClass = 0xD19C30;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD19C2C;   // table of functions
namespace exe {
inline s32 plane_class_construct_base(Word self) { return callVia<s32>(k3_007D1E50, 0x7D1E50, self); }
inline s32 MissionEntity_SetPartyRaceLuaMirror(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x928F50, self, {a1, a2, a3}); }
}
}
