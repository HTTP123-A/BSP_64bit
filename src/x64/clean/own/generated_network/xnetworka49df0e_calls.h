// xnetworka49df0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka49df0e_types.h"

namespace game::xnetworka49df0e {
constexpr u32 kText_CSession_Create_XSessionCreate = game::exe::var::text::CSession_Create_XSessionCreate;   // "CSession::Create()  -- >  XSessionCreate"
constexpr u32 kText_ONLINE_CSesssion_Delete = game::exe::var::text::ONLINE_CSesssion_Delete;   // " - - ONLINE - - CSesssion Delete "
constexpr u32 kText_ONLINE_Server_Join_Local_Player = game::exe::var::text::ONLINE_Server_Join_Local_Player;   // "  --  ONLINE  --  Server Join Local Player"
constexpr u32 kText_Warning_Failed_to_stop_QoS_listener_erro = game::exe::var::rdata::rdata_D24AE8;   // "Warning: Failed to stop QoS listener, error 0x%08x\n"
constexpr u32 kText_x_x_x_x_x_x_x_x_UnregisterKey_cNetworkCo = game::exe::var::text::x_x_x_x_x_x_x_x_UnregisterKey_cNetworkCo;   // "%x%x%x%x%x%x%x%x UnregisterKey cNetworkConsole::TerminateXNet() "
inline Ref<Object_45>& g_E188A8 = global<Ref<Object_45>>(game::exe::var::theGame);
inline Ref<Object_48>& g_F8A2FC = global<Ref<Object_48>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_9(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XLiveMatchmaking_RemoveResultAt(Word self, Word a1) { return callVia<s32>(k3_00A49920, game::exe::fn::network::BSP_XLiveMatchmaking_RemoveResultAt, self, {a1}); }
inline s32 XLiveHostQos_RemoveEntryAt(Word self, Word a1) { return callVia<s32>(k3_00A49990, game::exe::fn::network::BSP_XLiveHostQos_RemoveEntryAt, self, {a1}); }
inline s32 XLiveSession_End(Word self) { return callVia<s32>(k3_00A49B30, game::exe::fn::network::BSP_XLiveSession_End, self); }
inline s32 XLiveSession_SetUserProperties(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4A890, game::exe::fn::network::BSP_XLiveSession_SetUserProperties, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D3F2, game::exe::fn::network::fn_A4D3F2, 0, {a1, a2, a3}); }
inline s32 function_A4D416(Word a1) { return callVia<s32>(k3_00A4D416, game::exe::fn::network::fn_A4D416, 0, {a1}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D434(Word a1, Word a2) { return callVia<s32>(k3_00A4D434, game::exe::fn::network::fn_A4D434, 0, {a1, a2}); }
inline Object_6* function_A4D45E(Word a1) { return callVia<Object_6*>(k3_00A4D45E, game::exe::fn::network::fn_A4D45E, 0, {a1}); }
inline s32 function_A4D488(Word a1) { return callVia<s32>(k3_00A4D488, game::exe::fn::network::fn_A4D488, 0, {a1}); }
inline s32 XSessionDelete(Word a1, Word a2) { return callVia<s32>(k3_00A4D51E, game::exe::fn::network::XSessionDelete, 0, {a1, a2}); }
inline s32 XSessionCreate(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4D524, game::exe::fn::network::XSessionCreate, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 XSessionJoinLocal(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D52A, game::exe::fn::network::XSessionJoinLocal, 0, {a1, a2, a3, a4, a5}); }
inline s32 XNetQosListen(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D5F6, game::exe::fn::other::XNetQosListen, 0, {a1, a2, a3, a4, a5}); }
inline s32 XNetQosLookup(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<s32>(k3_00A4D5FC, game::exe::fn::other::XNetQosLookup, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 XUserSetProperty(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D602, game::exe::fn::other::XUserSetProperty, 0, {a1, a2, a3, a4}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
