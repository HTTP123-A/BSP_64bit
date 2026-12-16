// xscript839800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript839800e_types.h"

namespace game::xscript839800e {
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
namespace exe {
inline s32 STL_CopySettingsKeyedStrings(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839590, game::exe::fn::other::STL_CopySettingsKeyedStrings_00839590, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardSettingsKeyedStrings(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839640, game::exe::fn::other::STL_CopyBackwardSettingsKeyedStrings_00839640, 0, {a1, a2, a3}); }
}
}
