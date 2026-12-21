#pragma once
#include "../lanec_shared_layouts/xlayout42dfd0_calls.h"

namespace game::xlayout42dfd0::exe {
inline s32 function_57F5F0(Word self) { return callVia<s32>(k3_0057F5F0, game::exe::fn::other::fn_57F5F0, self); }
inline Object_28* STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_0065CD40, game::exe::fn::other::STL_Tree_Find_0065CD40, self, {a1, a2}); }
}
