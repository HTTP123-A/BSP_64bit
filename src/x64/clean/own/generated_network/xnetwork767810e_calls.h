// xnetwork767810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork767810e_types.h"

namespace game::xnetwork767810e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF8EBC;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CF8EB8;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D03824;   // table of functions
constexpr u32 kText_t = game::exe::var::rdata::rdata_CFF358;   // "`>t"
namespace exe {
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SessionMessage_BOMB_CREATE_Write(Word self, Word a1) { return callVia<s32>(k3_006E0690, game::exe::fn::weapons::BSP_SessionMessage_BOMB_CREATE_Write, self, {a1}); }
inline Object_4* MissionLuaVariant_AllocateLinkRecord() { return callVia<Object_4*>(k3_006EDEA0, game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord, 0); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return callVia<s32>(k3_00766F60, game::exe::fn::other::BSP_NetEntityCreateMessage_ConstructForRead, self); }
inline s32 MNetworkClient_TailEndLanSearch(Word self) { return callVia<s32>(k3_007828A0, game::exe::fn::network::BSP_MNetworkClient_TailEndLanSearch, self); }
inline s32 MNetworkClient_ClearHostsAndBeginLanSearch(Word self, Word a1, Word a2) { return callVia<s32>(k3_00785330, game::exe::fn::network::BSP_MNetworkClient_ClearHostsAndBeginLanSearch, self, {a1, a2}); }
}
}
