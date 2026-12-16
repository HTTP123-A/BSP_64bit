// xnetwork859c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork859c60e_types.h"

namespace game::xnetwork859c60e {
constexpr u32 kTable_MultiLobbyOptionRegistry = 0xCEF164;   // table of functions
constexpr u32 kTable_SessionMessage55Entry = 0xD16038;   // table of functions
constexpr u32 kTable_SessionMessage56 = 0xD16050;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_luaMW_ForceMultiScoreSend_failed = 0xD13A00;   // "luaMW_ForceMultiScoreSend failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline s32& g_F88290 = global<s32>(0xF88290);
inline u8& g_F88294 = global<u8>(0xF88294);
inline s32& g_F8894C = global<s32>(0xF8894C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 function_5672D0(Word self) { return call<s32>(0x5672D0, self); }
inline s32 function_569B00(Word self) { return call<s32>(0x569B00, self); }
inline s32 function_5724D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5724D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_576120(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x576120, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5761F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5761F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_576740(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x576740, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, 0x886920, self); }
}
}
