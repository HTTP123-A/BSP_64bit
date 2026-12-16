// xnetwork4c5f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4c5f10e_types.h"

namespace game::xnetwork4c5f10e {
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_After_GGame_deinit = 0xCE7824;   // "After GGame::deinit"
constexpr u32 kText_ONLINE_Update_Stats_Write_Status_code_x = 0xCE7748;   // " - - ONLINE - - Update Stats Write Status code %x and %x"
constexpr u32 kText_ONLINE_WriteStats_kaput = 0xCE76FC;   // " - - ONLINE - - WriteStats kaput"
constexpr u32 kText_ONLINE_WriteStats_userleft_d = 0xCE7720;   // " - - ONLINE - - WriteStats userleft %d"
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
inline Ref<Object_17>& g_E18678 = global<Ref<Object_17>>(0xE18678);
inline Ref<Object_18>& g_E1867C = global<Ref<Object_18>>(0xE1867C);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline Ref<Object_21>& g_E18DB0 = global<Ref<Object_21>>(0xE18DB0);
inline Ref<Object_23>& g_E1930C = global<Ref<Object_23>>(0xE1930C);
inline Ref<Object_22>& g_E19698 = global<Ref<Object_22>>(0xE19698);
inline Ref<AwardRegistry>& g_E19900 = global<Ref<AwardRegistry>>(0xE19900);
inline Ref<Object_9>& g_F8A2FC = global<Ref<Object_9>>(0xF8A2FC);
inline Ref<Object_27>& g_F8A304 = global<Ref<Object_27>>(0xF8A304);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D42E, 0, {a1, a2, a3}); }
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 AllocationStats_LogStartupReport(Word a1) { return call<s32>(0xBE3FD0, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429180, 0x429180, self, {a1, a2}); }
inline s32 GameClassRegistry_ClearGlobals() { return callVia<s32>(k3_004A9AC0, 0x4A9AC0, 0); }
inline s32 OnlineStats_WriteSessionStats(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0x4C04C0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 GameSingleton_00f87440_Destroy(Word self) { return callVia<s32>(k3_004C0E40, 0x4C0E40, self); }
inline s32 Singleton_Destroy(Word self) { return call<s32>(0x4C0EF0, self); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, 0x4C0FD0, self); }
inline Object_5* function_4C1F50() { return call<Object_5*>(0x4C1F50, 0); }
inline s32 function_4C1F70(Word self) { return call<s32>(0x4C1F70, self); }
inline s32 function_4C4CC0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4C4CC0, self, {a1, a2, a3}); }
inline s32 SessionMessageE4_Destruct(Word self) { return callVia<s32>(k3_004C5F10, 0x4C5F10, self); }
inline s32 WideString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004C8DD0, 0x4C8DD0, self, {a1}); }
inline s32 LocalisedEntry_Assign(Word self, Word a1) { return call<s32>(0x4C9220, self, {a1}); }
inline SessionMessageE4* SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<SessionMessageE4*>(k3_004C9780, 0x4C9780, self, {a1, a2}); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, 0x4CC7A0, 0, {a1, a2, a3}); }
inline s32 AwardRegistry_DestroyActualStorage(Word self) { return callVia<s32>(k3_006B9380, 0x6B9380, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
}
}
