#pragma once
#include "../generated_shared_layouts/xlayout8e0f40e_calls.h"

namespace game::xlayout8e0f40e::exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline Object_8* STL_PointerList_AllocateSentinel() { return callVia<Object_8*>(k3_008DB560, game::exe::fn::other::STL_PointerList_AllocateSentinel_008db560, 0); }
inline Object_10* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_008DB6A0, game::exe::fn::other::STL_List_BuyNode4_008DB6A0, 0, {a1, a2, a3}); }
inline s32 SessionMessage56_Construct(Word self) { return callVia<s32>(k3_008DC6A0, game::exe::fn::network::BSP_SessionMessage56_Construct, self); }
inline s32 SessionMessage57_Construct(Word self) { return callVia<s32>(k3_008DC840, game::exe::fn::network::BSP_SessionMessage57_Construct, self); }
inline s32 SessionMessage58_Construct(Word self) { return callVia<s32>(k3_008DCA00, game::exe::fn::network::BSP_SessionMessage58_Construct, self); }
inline s32 SessionMessage59_Construct(Word self) { return callVia<s32>(k3_008DCBC0, game::exe::fn::network::BSP_SessionMessage59_Construct, self); }
inline s32 SessionMessage60_Construct(Word self) { return callVia<s32>(k3_008DCD40, game::exe::fn::network::BSP_SessionMessage60_Construct, self); }
inline s32 SessionMessage61_Construct(Word self) { return callVia<s32>(k3_008DCEC0, game::exe::fn::network::BSP_SessionMessage61_Construct, self); }
inline s32 SessionMessage62_Construct(Word self) { return callVia<s32>(k3_008DD040, game::exe::fn::network::BSP_SessionMessage62_Construct, self); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return callVia<s32>(k3_008DE2A0, game::exe::fn::other::STL_List_CheckedSizeAdd_008de2a0, self, {a1}); }
inline s32 SessionMessage55_Construct(Word self) { return callVia<s32>(k3_008E0170, game::exe::fn::network::BSP_SessionMessage55_Construct, self); }
}
