// xnetworka4aed0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka4aed0e_types.h"

namespace game::xnetworka4aed0e {
constexpr u32 kImport_xlive_1082 = game::exe::var::import::xlive_ordinal_1082;   // import
constexpr u32 kText_Failed_to_start_QoS_listener_error_0x_08 = game::exe::var::rdata::rdata_D24ABC;   // "Failed to start QoS listener, error 0x%08x\n"
constexpr u32 kText_MatchMaking_Query_ID_s = game::exe::var::text::MatchMaking_Query_ID_s;   // "MatchMaking Query ID %s"
constexpr u32 kText_ONLINE_Server_Remove_Local = game::exe::var::text::ONLINE_Server_Remove_Local;   // "  --  ONLINE  --  Server Remove Local"
constexpr u32 kText_ONLINE_Server_Remove_Remote_Player_llx = game::exe::var::text::ONLINE_Server_Remove_Remote_Player_llx;   // "  --  ONLINE  --  Server Remove Remote Player %llx"
inline s32& g_E0E3F0 = global<s32>(game::exe::var::data::data_E0E3F0);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline Ref<Object_7>& g_F8A2FC = global<Ref<Object_7>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline s32& g_F8AC08 = global<s32>(game::exe::var::data::data_F8AC08);
inline s32& g_F8AC0C = global<s32>(game::exe::var::data::data_F8AC0C);
inline s32& g_F8AC10 = global<s32>(game::exe::var::data::data_F8AC10);
inline s32& g_F8AC14 = global<s32>(game::exe::var::data::data_F8AC14);
inline s32& g_F8AC20 = global<s32>(game::exe::var::data::data_F8AC20);
inline u8& g_F8AC28 = global<u8>(game::exe::var::data::data_F8AC28);
inline s32& g_F8AC30 = global<s32>(game::exe::var::data::data_F8AC30);
inline s32& g_F8AC34 = global<s32>(game::exe::var::data::data_F8AC34);
inline s32& g_F8AEFC = global<s32>(game::exe::var::data::data_F8AEFC);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 XLiveSession_FlagRestart_Provisional(Word self) { return callVia<s32>(k3_00A49A00, game::exe::fn::network::BSP_XLiveSession_FlagRestart_Provisional, self); }
inline s32 XLiveSession_StopQosListen(Word self) { return callVia<s32>(k3_00A49C80, game::exe::fn::network::BSP_XLiveSession_StopQosListen, self); }
inline s32 XLiveSession_TerminateXNet(Word self) { return callVia<s32>(k3_00A4A790, game::exe::fn::network::BSP_XLiveSession_TerminateXNet, self); }
inline s32 XLiveSession_JoinLocalPlayer(Word self) { return callVia<s32>(k3_00A4AE70, game::exe::fn::network::BSP_XLiveSession_JoinLocalPlayer, self); }
inline s32 XLiveSession_LeaveLocalPlayer(Word self) { return callVia<s32>(k3_00A4AED0, game::exe::fn::network::BSP_XLiveSession_LeaveLocalPlayer, self); }
inline s32 XLiveSession_CompleteDelete(Word self) { return callVia<s32>(k3_00A4AF20, game::exe::fn::network::BSP_XLiveSession_CompleteDelete, self); }
inline s32 XLiveMatchmaking_CancelSearch(Word self) { return callVia<s32>(k3_00A4AF70, game::exe::fn::network::BSP_XLiveMatchmaking_CancelSearch, self); }
inline s32 XLiveSession_CompleteCreate(Word self) { return callVia<s32>(k3_00A4B030, game::exe::fn::network::BSP_XLiveSession_CompleteCreate, self); }
inline s32 XLiveMatchmaking_Reset(Word self) { return callVia<s32>(k3_00A4B250, game::exe::fn::network::BSP_XLiveMatchmaking_Reset, self); }
inline s32 function_A4D416(Word a1) { return callVia<s32>(k3_00A4D416, game::exe::fn::network::fn_A4D416, 0, {a1}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D45E(Word a1) { return callVia<s32>(k3_00A4D45E, game::exe::fn::network::fn_A4D45E, 0, {a1}); }
inline s32 function_A4D4A6(Word a1) { return callVia<s32>(k3_00A4D4A6, game::exe::fn::network::fn_A4D4A6, 0, {a1}); }
inline s32 XSessionLeaveLocal(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D530, game::exe::fn::network::XSessionLeaveLocal, 0, {a1, a2, a3, a4}); }
inline s32 XSessionLeaveRemote(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D536, game::exe::fn::network::XSessionLeaveRemote, 0, {a1, a2, a3, a4}); }
inline s32 XNetQosListen(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D5F6, game::exe::fn::other::XNetQosListen, 0, {a1, a2, a3, a4, a5}); }
inline s32 XSessionSearchEx(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00A4D608, game::exe::fn::network::XSessionSearchEx, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline bool NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<bool>(k3_0043E9A0, game::exe::fn::other::BSP_NativeString_MatchesAtOffset, self, {a1, a2}); }
}
}
