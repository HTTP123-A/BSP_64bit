// xnetworka4b7f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka4b7f0e_types.h"

namespace game::xnetworka4b7f0e {
constexpr u32 kFunction_XLiveIpc_DecodeProbe = 0xA4BD80;
constexpr u32 kFunction_XLiveIpc_EncodeProbe = 0xA4BD40;
constexpr u32 kImport_GetLastError = 0xCE2258;   // import
constexpr u32 kImport_GetSystemTime = 0xCE226C;   // import
constexpr u32 kImport_SetEvent = 0xCE22B4;   // import
constexpr u32 kImport_Sleep = 0xCE2230;   // import
constexpr u32 kImport_WaitForSingleObject = 0xCE22B0;   // import
constexpr u32 kText_MatchMaking_Query_ID_s = 0xD24C3C;   // "MatchMaking Query ID %s"
constexpr u32 kText_MatchMaking_Query_Set_Mode_COMPETITIVE = 0xD24CDC;   // "MatchMaking Query Set Mode COMPETITIVE"
constexpr u32 kText_MatchMaking_Query_Set_Mode_DUEL = 0xD24CBC;   // "MatchMaking Query Set Mode DUEL"
constexpr u32 kText_MatchMaking_Query_Set_Mode_ESCORT = 0xD24C98;   // "MatchMaking Query Set Mode ESCORT"
constexpr u32 kText_MatchMaking_Query_Set_Mode_IC = 0xD24C54;   // "MatchMaking Query Set Mode IC"
constexpr u32 kText_MatchMaking_Query_Set_Mode_SIEGE = 0xD24C74;   // "MatchMaking Query Set Mode SIEGE"
inline s32& g_CE225C = global<s32>(0xCE225C);
inline Ref<Object_8>& g_F8A2FC = global<Ref<Object_8>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline s32& g_F8AC38 = global<s32>(0xF8AC38);
inline s32& g_F8AC3C = global<s32>(0xF8AC3C);
inline s32& g_F8AC40 = global<s32>(0xF8AC40);
inline s32& g_F8AC44 = global<s32>(0xF8AC44);
inline s32& g_F8AC50 = global<s32>(0xF8AC50);
inline u8& g_F8AC58 = global<u8>(0xF8AC58);
inline s32& g_F8AC60 = global<s32>(0xF8AC60);
inline s32& g_F8AC68 = global<s32>(0xF8AC68);
inline u8& g_F8AC70 = global<u8>(0xF8AC70);
inline s32& g_F8AC78 = global<s32>(0xF8AC78);
inline s32& g_F8AC80 = global<s32>(0xF8AC80);
inline u8& g_F8AC88 = global<u8>(0xF8AC88);
inline u32& g_F8AC90 = global<u32>(0xF8AC90);
inline Ref<Object_26>& g_F8B9A0 = global<Ref<Object_26>>(0xF8B9A0);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 XLiveMatchmaking_CancelSearch(Word self) { return callVia<s32>(k3_00A4AF70, 0xA4AF70, self); }
inline s32 XLiveMatchmaking_SelectQueryId(Word a1, Word a2) { return call<s32>(0xA4B490, 0, {a1, a2}); }
inline s32 XLiveIpc_Destroy(Word self) { return callVia<s32>(k3_00A4BDE0, 0xA4BDE0, self); }
inline s32 XSessionSearchEx(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return call<s32>(0xA4D608, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 XLivePipe_Close(Word a1) { return call<s32>(0xA5DE68, 0, {a1}); }
inline s32 PipeIPC_BeginRead(Word a1, Word a2, Word a3) { return call<s32>(0xA5DEAA, 0, {a1, a2, a3}); }
inline s32 PipeIPC_FinishRead(Word a1, Word a2, Word a3) { return call<s32>(0xA5DEE8, 0, {a1, a2, a3}); }
inline s32 PipeIPC_BeginWrite(Word a1, Word a2, Word a3) { return call<s32>(0xA5DF20, 0, {a1, a2, a3}); }
inline s32 PipeIPC_FinishWrite(Word a1, Word a2, Word a3) { return call<s32>(0xA5DF5E, 0, {a1, a2, a3}); }
inline s32 PipeIPC_EncodeXlivePipeFrame(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA5E055, 0, {a1, a2, a3, a4, a5}); }
inline s32 PipeIPC_DecodeXlivePipeFrame(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA5E09E, 0, {a1, a2, a3, a4, a5}); }
inline s32 XLivePipeProtocol_DestructValueLock(Word self) { return call<s32>(0xA5F91E, self); }
inline Object_25* function_AA83F0(Word self) { return callVia<Object_25*>(k3_00AA83F0, 0xAA83F0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, 0x4C5E20, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 WideString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00770E50, 0x770E50, self, {a1, a2, a3}); }
}
}
