// xships9539e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships9539e0e_types.h"

namespace game::xships9539e0e {
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(game::exe::var::view);
namespace exe {
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, game::exe::fn::entity::isAliveAndVisible, self); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, game::exe::fn::unit::show, self, {a1}); }
}
}
