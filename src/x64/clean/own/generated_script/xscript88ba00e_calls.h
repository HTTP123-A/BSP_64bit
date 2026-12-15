// xscript88ba00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript88ba00e_types.h"

namespace game::xscript88ba00e {

namespace exe {
inline bool LuaValue_IsEntityHandle(Word self) { return call<bool>(0x8889C0, self); }
inline bool LuaObject_IsVector3Table(Word self) { return call<bool>(0x88B840, self); }
}
}
