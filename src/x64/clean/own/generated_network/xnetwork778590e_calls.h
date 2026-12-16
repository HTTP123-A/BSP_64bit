// xnetwork778590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork778590e_types.h"

namespace game::xnetwork778590e {
constexpr u32 kTable_SessionMessage = 0xCED548;   // table of functions
constexpr u32 kTable_SessionMessage75 = 0xD02C90;   // table of functions
constexpr u32 kTable_SessionMessage79 = 0xD02CCC;   // table of functions
constexpr u32 kTable_SessionMessage97 = 0xD02D1C;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_9>& g_F89A54 = global<Ref<Object_9>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_9>& g_F89AA8 = global<Ref<Object_9>>(0xF89AA8);
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(0xBF55BE, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_004294F0, 0x4294F0, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_16* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_16*>(k3_0070D070, 0x70D070, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 Transform_SetIdentity(Word self, Word a1) { return callVia<s32>(k3_0075B500, 0x75B500, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 GamePeerPairs_Reset(Word self) { return callVia<s32>(k3_00778590, 0x778590, self); }
}
}
