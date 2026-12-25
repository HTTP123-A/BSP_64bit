#pragma once
#include "../generated_shared_layouts/xlayout774dc0e_calls.h"

namespace game::xlayout774dc0e::exe {
inline s32* function_76E990() { return callVia<s32*>(k3_0076E990, game::exe::fn::other::fn_76E990, 0); }
inline s32 function_774050(Word self) { return callVia<s32>(k3_00774050, game::exe::fn::text::clearNetworkNames, self); }
inline s32 function_7745A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_007745A0, game::exe::fn::text::insertNetworkNames, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_11* function_7750E0(Word self, Word a1) { return callVia<Object_11*>(k3_007750E0, game::exe::fn::text::copyNetworkNames, self, {a1}); }
}
