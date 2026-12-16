// xnetwork4d9ca0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4d9ca0e_types.h"

namespace game::xnetwork4d9ca0e {
constexpr u32 kTable_Session = 0xCEB138;   // table of functions
constexpr u32 kTable_SessionMessage87 = 0xCECCB4;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E08874 = global<s32>(0xE08874);
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(0xE198AC);
inline Ref<Object_6>& g_E198B4 = global<Ref<Object_6>>(0xE198B4);
inline Ref<Object_7>& g_E198B8 = global<Ref<Object_7>>(0xE198B8);
inline s32& g_E198C4 = global<s32>(0xE198C4);
namespace exe {
inline s32 function_A4C2C0() { return call<s32>(0xA4C2C0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 function_4B5800(Word self) { return call<s32>(0x4B5800, self); }
inline Object_1* function_4B8B00(Word self) { return callVia<Object_1*>(k3_004B8B00, 0x4B8B00, self); }
inline s32 function_4C1710(Word self) { return call<s32>(0x4C1710, self); }
inline s32 Game_DrainStateRequests(Word self) { return callVia<s32>(k3_004C88A0, 0x4C88A0, self); }
inline s32 LocalisedEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004CC390, 0x4CC390, self, {a1}); }
inline s32 function_4CE210(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CE210, 0x4CE210, 0, {a1, a2, a3}); }
inline Object_1* function_4CE860(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_004CE860, 0x4CE860, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_4CF790() { return callVia<s32>(k3_004CF790, 0x4CF790, 0); }
inline s32 function_4D0920(Word a1, Word a2, Word a3) { return call<s32>(0x4D0920, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, 0x4D0B80, self, edx_, {a1, a2}); }
inline Object_1* function_4D46E0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_004D46E0, 0x4D46E0, self, {a1, a2, a3}); }
inline Object_1* function_4D7440(Word self, Word a1, Word a2, Word a3) { return call<Object_1*>(0x4D7440, self, {a1, a2, a3}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 Game_TeardownSessionState(Word self) { return call<s32>(0x4DA780, self); }
inline s32 STL_LocalisedEntryVector_Resize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return call<s32>(0x4DC2C0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_ReceivePlayerUnlockUnit(Word self, Word a1) { return callVia<s32>(k3_0076CB30, 0x76CB30, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
}
}
