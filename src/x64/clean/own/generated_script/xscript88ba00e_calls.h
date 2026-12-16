// xscript88ba00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript88ba00e_types.h"

namespace game::xscript88ba00e {

namespace exe {
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, self); }
inline bool LuaObject_IsVector3Table(Word self) { return callVia<bool>(k3_0088B840, game::exe::fn::luaObject::isVector3Table, self); }
}
}
