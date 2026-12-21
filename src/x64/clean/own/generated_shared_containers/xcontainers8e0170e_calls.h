#pragma once
#include "../generated_shared_layouts/xlayout8e0170e_calls.h"

namespace game::xlayout8e0170e::exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_23* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_008DB6A0, game::exe::fn::other::STL_List_BuyNode4_008DB6A0, 0, {a1, a2, a3}); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return callVia<s32>(k3_008DE2A0, game::exe::fn::other::STL_List_CheckedSizeAdd_008de2a0, self, {a1}); }
inline String* function_8E07D0(Word a1, Word a2, Word a3) { return callVia<String*>(k3_008E07D0, game::exe::fn::network::fn_8E07D0, 0, {a1, a2, a3}); }
inline String* function_8E0860(Word a1, Word a2, Word a3) { return callVia<String*>(k3_008E0860, game::exe::fn::network::fn_8E0860, 0, {a1, a2, a3}); }
}
