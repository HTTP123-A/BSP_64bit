// xnetwork767810e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork767810e_types.h"

namespace game::xnetwork767810e {
constexpr u32 kTable_SessionMessage = 0xCF8EBC;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCF8EB8;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xCFF354;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD03824;   // table of functions
constexpr u32 kText_t = 0xCFF358;   // "`>t"
namespace exe {
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, 0x429790, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SessionMessage_BOMB_CREATE_Write(Word self, Word a1) { return callVia<s32>(k3_006E0690, 0x6E0690, self, {a1}); }
inline Object_4* MissionLuaVariant_AllocateLinkRecord() { return call<Object_4*>(0x6EDEA0, 0); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return call<s32>(0x765000, self, {a1}); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return callVia<s32>(k3_00766F60, 0x766F60, self); }
inline s32 MNetworkClient_TailEndLanSearch(Word self) { return callVia<s32>(k3_007828A0, 0x7828A0, self); }
inline s32 MNetworkClient_ClearHostsAndBeginLanSearch(Word self, Word a1, Word a2) { return call<s32>(0x785330, self, {a1, a2}); }
}
}
