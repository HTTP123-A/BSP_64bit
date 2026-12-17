// xnetworka39480e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka39480e_types.h"

namespace game::xnetworka39480e {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D23BC0;   // table of functions
constexpr u32 kText_EnumeratingServers_d_LastErrorCode_d = game::exe::var::text::EnumeratingServers_d_LastErrorCode_d;   // "EnumeratingServers %d, LastErrorCode: %d"
constexpr u32 kText_GameFound_HA_d_d_d_d_BCA_d_d_d_d = game::exe::var::text::GameFound_HA_d_d_d_d_BCA_d_d_d_d;   // " GameFound - HA: %d.%d.%d.%d (BCA: %d.%d.%d.%d )"
constexpr u32 kText_Invite = game::exe::var::text::Invite;   // "Invite"
constexpr u32 kText_NETWORK_CLIENT_SessionDelete = game::exe::var::text::NETWORK_CLIENT_SessionDelete;   // "NETWORK: CLIENT --- SessionDelete"
constexpr u32 kText_NETWORK_CLIENT_SessionDeleted = game::exe::var::text::NETWORK_CLIENT_SessionDeleted;   // "NETWORK: CLIENT --- SessionDeleted"
constexpr u32 kText_ONLINE_Client_Join_Remote_Player_llx_s = game::exe::var::text::ONLINE_Client_Join_Remote_Player_llx_s;   // "  --  ONLINE  --  Client Join Remote Player %llx   %s"
constexpr u32 kText_ONLINE____Client_Session_hiba_x_x_x = game::exe::var::text::ONLINE_Client_Session_hiba_x_x_x;   // "__ ONLINE __ Client Session hiba %x %x %x"
constexpr u32 kText_ONLINE_cNetworkClient_SessionEnd = game::exe::var::text::ONLINE_cNetworkClient_SessionEnd;   // "  --  ONLINE  --  cNetworkClient  SessionEnd"
constexpr u32 kText_cNetworkClient_Connect_XSessionCreate = game::exe::var::text::cNetworkClient_Connect_XSessionCreate;   // "cNetworkClient::Connect() --> XSessionCreate"
constexpr u32 kText_ki_a_franc_kuldozget_nekem_csomagokat_a = game::exe::var::text::ki_a_franc_kuldozget_nekem_csomagokat_a;   // "ki a franc kuldozget nekem csomagokat a szerveren kivul???"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_25>& g_F8A2FC = global<Ref<Object_25>>(game::exe::var::networkSession);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_27>& g_1090AB0 = global<Ref<Object_27>>(game::exe::var::timer);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_4254B0_9(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 cNetworkConsole_Construct(Word self) { return callVia<s32>(k3_00A390E0, game::exe::fn::network::BSP_cNetworkConsole_Construct, self); }
inline s32 SessionTransport_EnqueueNormal(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39160, game::exe::fn::network::BSP_SessionTransport_EnqueueNormal, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_RecvFromLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C080, game::exe::fn::network::BSP_NetworkConsoleSend_RecvFromLocked, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_SendToLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C140, game::exe::fn::network::BSP_NetworkConsoleSend_SendToLocked, self, {a1, a2, a3, a4}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D3F2, game::exe::fn::network::fn_A4D3F2, 0, {a1, a2, a3}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D488(Word a1) { return callVia<s32>(k3_00A4D488, game::exe::fn::network::fn_A4D488, 0, {a1}); }
inline s32 function_A4D494(Word a1) { return callVia<s32>(k3_00A4D494, game::exe::fn::network::fn_A4D494, 0, {a1}); }
inline s32 function_A4D4A6(Word a1) { return callVia<s32>(k3_00A4D4A6, game::exe::fn::network::fn_A4D4A6, 0, {a1}); }
inline s32 XSocketWSAGetLastError() { return callVia<s32>(k3_00A4D4E8, game::exe::fn::other::XSocketWSAGetLastError, 0); }
inline s32 XNetRegisterKey(Word a1, Word a2) { return callVia<s32>(k3_00A4D4F4, game::exe::fn::other::XNetRegisterKey, 0, {a1, a2}); }
inline s32 XNetCreateKey(Word a1, Word a2) { return callVia<s32>(k3_00A4D4FA, game::exe::fn::other::XNetCreateKey, 0, {a1, a2}); }
inline s32 XSessionStart(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D50C, game::exe::fn::network::XSessionStart, 0, {a1, a2, a3}); }
inline s32 XSessionEnd(Word a1, Word a2) { return callVia<s32>(k3_00A4D512, game::exe::fn::network::XSessionEnd, 0, {a1, a2}); }
inline s32 XSessionJoinRemote(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D518, game::exe::fn::network::XSessionJoinRemote, 0, {a1, a2, a3, a4, a5}); }
inline s32 XSessionDelete(Word a1, Word a2) { return callVia<s32>(k3_00A4D51E, game::exe::fn::network::XSessionDelete, 0, {a1, a2}); }
inline s32 XSessionCreate(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00A4D524, game::exe::fn::network::XSessionCreate, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
}
}
