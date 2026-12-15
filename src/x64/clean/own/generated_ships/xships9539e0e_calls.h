// xships9539e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships9539e0e_types.h"

namespace game::xships9539e0e {
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(0xE198C4);
namespace exe {
inline bool UnitInstance_IsAliveAndVisible(Word self) { return call<bool>(0x43F080, self); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return call<s32>(0x647300, self, {a1}); }
}
}
