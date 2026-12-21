#pragma once
#include "../lanec_shared_layouts/xlayout8dd0a0_calls.h"

namespace game::xlayout8dd0a0::exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 function_8DA530(Word self) { return callVia<s32>(k3_008DA530, game::exe::fn::other::fn_8DA530, self); }
inline Object_13* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_008DB6A0, game::exe::fn::other::STL_List_BuyNode4_008DB6A0, 0, {a1, a2, a3}); }
inline s32 MapPingEntry_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_008DC210, game::exe::fn::other::BSP_MapPingEntry_DescribeProperties, self, {a1}); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return callVia<s32>(k3_008DE2A0, game::exe::fn::other::STL_List_CheckedSizeAdd_008de2a0, self, {a1}); }
inline s32 STL_SetPtr_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DE6A0, game::exe::fn::other::STL_SetPtr_Insert_008de6a0, self, {a1, a2}); }
inline Observer* SessionMessage55Entry_ReadProperties(Word self, Word a1) { return callVia<Observer*>(k3_008DEC10, game::exe::fn::network::BSP_SessionMessage55Entry_ReadProperties, self, {a1}); }
}
