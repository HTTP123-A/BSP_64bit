#pragma once
#include "../generated_shared_layouts/xlayout786be0e_calls.h"

namespace game::xlayout786be0e::exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D1510, game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {a1, a2, a3, a4}); }
inline Object_5* NativeString_FromUnsigned(Word self, Word a1) { return callVia<Object_5*>(k3_005F1750, game::exe::fn::other::BSP_NativeString_FromUnsigned_005f1750, self, {a1}); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, game::exe::fn::network::BSP_GamePeerRows_Reset_007868C0, self, {a1}); }
inline Object_24* function_78BEA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_0078BEA0, game::exe::fn::other::fn_78BEA0, self, {a1, a2, a3, a4}); }
}
