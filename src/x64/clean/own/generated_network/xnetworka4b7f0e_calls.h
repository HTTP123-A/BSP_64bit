// xnetworka4b7f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka4b7f0e_types.h"

namespace game::xnetworka4b7f0e {
constexpr u32 kFunction_XLiveIpc_DecodeProbe = game::exe::fn::network::BSP_XLiveIpc_DecodeProbe;
constexpr u32 kFunction_XLiveIpc_EncodeProbe = game::exe::fn::network::BSP_XLiveIpc_EncodeProbe;
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kImport_GetSystemTime = game::exe::var::imports::systemTime;   // import
constexpr u32 kImport_SetEvent = game::exe::var::import::kernel32_SetEvent;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
constexpr u32 kImport_WaitForSingleObject = game::exe::var::import::kernel32_WaitForSingleObject;   // import
constexpr u32 kText_MatchMaking_Query_ID_s = game::exe::var::text::MatchMaking_Query_ID_s;   // "MatchMaking Query ID %s"
constexpr u32 kText_MatchMaking_Query_Set_Mode_COMPETITIVE = game::exe::var::text::MatchMaking_Query_Set_Mode_COMPETITIVE;   // "MatchMaking Query Set Mode COMPETITIVE"
constexpr u32 kText_MatchMaking_Query_Set_Mode_DUEL = game::exe::var::text::MatchMaking_Query_Set_Mode_DUEL;   // "MatchMaking Query Set Mode DUEL"
constexpr u32 kText_MatchMaking_Query_Set_Mode_ESCORT = game::exe::var::text::MatchMaking_Query_Set_Mode_ESCORT;   // "MatchMaking Query Set Mode ESCORT"
constexpr u32 kText_MatchMaking_Query_Set_Mode_IC = game::exe::var::text::MatchMaking_Query_Set_Mode_IC;   // "MatchMaking Query Set Mode IC"
constexpr u32 kText_MatchMaking_Query_Set_Mode_SIEGE = game::exe::var::text::MatchMaking_Query_Set_Mode_SIEGE;   // "MatchMaking Query Set Mode SIEGE"
inline s32& g_CE225C = global<s32>(game::exe::var::imports::closeHandle);
inline Ref<Object_8>& g_F8A2FC = global<Ref<Object_8>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline s32& g_F8AC38 = global<s32>(game::exe::var::data::data_F8AC38);
inline s32& g_F8AC3C = global<s32>(game::exe::var::data::data_F8AC3C);
inline s32& g_F8AC40 = global<s32>(game::exe::var::data::data_F8AC40);
inline s32& g_F8AC44 = global<s32>(game::exe::var::data::data_F8AC44);
inline s32& g_F8AC50 = global<s32>(game::exe::var::data::data_F8AC50);
inline u8& g_F8AC58 = global<u8>(game::exe::var::data::data_F8AC58);
inline s32& g_F8AC60 = global<s32>(game::exe::var::data::data_F8AC60);
inline s32& g_F8AC68 = global<s32>(game::exe::var::data::data_F8AC68);
inline u8& g_F8AC70 = global<u8>(game::exe::var::data::data_F8AC70);
inline s32& g_F8AC78 = global<s32>(game::exe::var::data::data_F8AC78);
inline s32& g_F8AC80 = global<s32>(game::exe::var::data::data_F8AC80);
inline u8& g_F8AC88 = global<u8>(game::exe::var::data::data_F8AC88);
inline u32& g_F8AC90 = global<u32>(game::exe::var::data::data_F8AC90);
inline Ref<Object_26>& g_F8B9A0 = global<Ref<Object_26>>(game::exe::var::data::data_F8B9A0);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XLiveMatchmaking_CancelSearch(Word self) { return callVia<s32>(k3_00A4AF70, game::exe::fn::network::BSP_XLiveMatchmaking_CancelSearch, self); }
inline s32 XLiveMatchmaking_SelectQueryId(Word a1, Word a2) { return callVia<s32>(k3_00A4B490, game::exe::fn::network::BSP_XLiveMatchmaking_SelectQueryId, 0, {a1, a2}); }
inline s32 XLiveIpc_Destroy(Word self) { return callVia<s32>(k3_00A4BDE0, game::exe::fn::network::BSP_XLiveIpc_Destroy, self); }
inline s32 XSessionSearchEx(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00A4D608, game::exe::fn::network::XSessionSearchEx, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 XLivePipe_Close(Word a1) { return call<s32>(game::exe::fn::network::BSP_XLivePipe_Close, 0, {a1}); }
inline s32 PipeIPC_BeginRead(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_BeginRead, 0, {a1, a2, a3}); }
inline s32 PipeIPC_FinishRead(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_FinishRead, 0, {a1, a2, a3}); }
inline s32 PipeIPC_BeginWrite(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_BeginWrite, 0, {a1, a2, a3}); }
inline s32 PipeIPC_FinishWrite(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::other::BSP_PipeIPC_FinishWrite, 0, {a1, a2, a3}); }
inline s32 PipeIPC_EncodeXlivePipeFrame(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::network::BSP_PipeIPC_EncodeXlivePipeFrame_00a5e055, 0, {a1, a2, a3, a4, a5}); }
inline s32 PipeIPC_DecodeXlivePipeFrame(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::network::BSP_PipeIPC_DecodeXlivePipeFrame_00a5e09e, 0, {a1, a2, a3, a4, a5}); }
inline s32 XLivePipeProtocol_DestructValueLock(Word self) { return call<s32>(game::exe::fn::network::BSP_XLivePipeProtocol_DestructValueLock, self); }
inline Object_25* function_AA83F0(Word self) { return callVia<Object_25*>(k3_00AA83F0, game::exe::fn::network::fn_AA83F0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 WideString_Assign(Word self, Word a1) { return callVia<s32>(k3_004C5E20, game::exe::fn::menu::assignWide, self, {a1}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 WideString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00770E50, game::exe::fn::other::BSP_WideString_Substring, self, {a1, a2, a3}); }
}
}
