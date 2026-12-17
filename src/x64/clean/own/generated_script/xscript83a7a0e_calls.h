// xscript83a7a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript83a7a0e_types.h"

namespace game::xscript83a7a0e {

namespace exe {
inline s32 STL_UninitializedFillNSettingsKeyedStrings(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00839FD0, game::exe::fn::app::STL_UninitializedFillNSettingsKeyedStrings_00839, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitializedFillNSettingsRecords30(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0083A0C0, game::exe::fn::app::STL_UninitializedFillNSettingsRecords30_0083A0C0, self, edx_, {a1, a2, a3, a4}); }
}
}
