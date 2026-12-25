#pragma once
#include "../lanec_shared_layouts/xlayout767b90_calls.h"

namespace game::xlayout767b90::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_Read(Word self, Word a1) { return callVia<s32>(k3_00767E30, game::exe::fn::other::BSP_NetEntityCreateMessage_Read, self, {a1}); }
inline Object_19* function_76E990() { return callVia<Object_19*>(k3_0076E990, game::exe::fn::other::fn_76E990, 0); }
inline s32 function_773740(Word self, Word a1) { return callVia<s32>(k3_00773740, game::exe::fn::text::growNetworkNames, self, {a1}); }
inline s32 function_774050(Word self) { return callVia<s32>(k3_00774050, game::exe::fn::text::clearNetworkNames, self); }
inline s32 function_776050(Word self, Word a1) { return callVia<s32>(k3_00776050, game::exe::fn::network::fn_776050, self, {a1}); }
}
