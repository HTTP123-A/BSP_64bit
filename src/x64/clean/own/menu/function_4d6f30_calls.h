#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_4d6f30_types.h"

namespace game::menu_function_4d6f30 {

namespace exe {
inline s32 function_4CEA30(Word self, Word a1) { return callVia<s32>(k3_004CEA30, game::exe::fn::other::fn_4CEA30, self, {a1}); }
inline Object_4* function_4D0E10(Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_004D0E10, game::exe::fn::mission::fn_4D0E10, 0, {a1, a2, a3}); }
}
}
