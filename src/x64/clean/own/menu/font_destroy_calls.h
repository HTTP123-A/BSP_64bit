#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "font_destroy_types.h"

namespace game::menu_font_destroy {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 function_AD40D0(Word self) { return callVia<s32>(k3_00AD40D0, game::exe::fn::other::fn_AD40D0, self); }
inline s32 function_AD4B60(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AD4B60, game::exe::fn::other::fn_AD4B60, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
