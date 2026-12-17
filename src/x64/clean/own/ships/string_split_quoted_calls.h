#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "string_split_quoted_types.h"

namespace game::ships_string_split_quoted {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CDBE0, game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, self, {a1, a2, a3}); }
inline s32 function_849170(Word self, Word a1) { return callVia<s32>(k3_00849170, game::exe::fn::shared::fn_849170, self, {a1}); }
}
}
