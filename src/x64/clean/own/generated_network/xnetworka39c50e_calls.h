// xnetworka39c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka39c50e_types.h"

namespace game::xnetworka39c50e {
constexpr u32 kImport_xlive_1082 = game::exe::var::import::xlive_ordinal_1082;   // import
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D23BC0;   // table of functions
constexpr u32 kText_Invite = game::exe::var::text::Invite;   // "Invite"
constexpr u32 kText_ONLINE_Client_Join_Local_Player_s = game::exe::var::text::ONLINE_Client_Join_Local_Player_s;   // "  --  ONLINE  --  Client Join Local Player %s"
constexpr u32 kText_ONLINE_Client_Remove_Local_Player = game::exe::var::text::ONLINE_Client_Remove_Local_Player;   // "  --  ONLINE  --  Client Remove Local Player"
constexpr u32 kText_ONLINE_Client_Remove_Remote_Player_llx = game::exe::var::text::ONLINE_Client_Remove_Remote_Player_llx;   // "  --  ONLINE  --  Client Remove Remote Player %llx "
inline s32& g_E08898 = global<s32>(game::exe::var::menu::errorExitValue);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline WideString& g_E1953C = global<WideString>(game::exe::var::data::paddedMessageText);
inline Ref<Object_6>& g_F8A2FC = global<Ref<Object_6>>(game::exe::var::networkSession);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NetworkConsoleBase_HandlePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39060, game::exe::fn::network::BSP_NetworkConsoleBase_HandlePacket, self, {a1, a2, a3, a4}); }
inline s32 cNetworkConsole_OpenSockets(Word self) { return callVia<s32>(k3_00A39300, game::exe::fn::network::BSP_cNetworkConsole_OpenSockets, self); }
inline s32 cNetworkConsole_RegisterKey(Word self) { return callVia<s32>(k3_00A39480, game::exe::fn::network::BSP_cNetworkConsole_RegisterKey, self); }
inline s32 cNetworkConsole_UnregisterKey(Word self) { return callVia<s32>(k3_00A394C0, game::exe::fn::network::BSP_cNetworkConsole_UnregisterKey, self); }
inline s32 cNetworkConsole_CloseSockets(Word self) { return callVia<s32>(k3_00A39500, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, self); }
inline s32 function_A39550(Word self) { return callVia<s32>(k3_00A39550, game::exe::fn::network::fn_A39550, self); }
inline s32 cNetworkClient_DeleteSession(Word self) { return callVia<s32>(k3_00A397D0, game::exe::fn::network::BSP_cNetworkClient_DeleteSession, self); }
inline s32 cNetworkClient_EnumerateLanServers(Word self) { return callVia<s32>(k3_00A39900, game::exe::fn::network::BSP_cNetworkClient_EnumerateLanServers, self); }
inline s32 cNetworkClient_LeaveLocalPlayer(Word self) { return callVia<s32>(k3_00A39CC0, game::exe::fn::network::BSP_cNetworkClient_LeaveLocalPlayer, self); }
inline WideString* WideString_AssignCString(Word self, Word a1) { return callVia<WideString*>(k3_00A3A0C0, game::exe::fn::other::BSP_WideString_AssignCString, self, {a1}); }
inline s32 WideString_AssignPadded(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A3A110, game::exe::fn::other::BSP_WideString_AssignPadded, self, edx_); }
inline s32 NetworkConsoleSend_SetOption150(Word self, Word a1) { return callVia<s32>(k3_00A3AC80, game::exe::fn::network::BSP_NetworkConsoleSend_SetOption150, self, {a1}); }
inline s32 NetworkConsoleSend_RegisterSocket(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3B7F0, game::exe::fn::network::BSP_NetworkConsoleSend_RegisterSocket, self, {a1, a2}); }
inline s32 NetworkConsoleSend_ActivateFirstFreeChannel(Word self, Word a1) { return callVia<s32>(k3_00A3BAA0, game::exe::fn::network::BSP_NetworkConsoleSend_ActivateFirstFreeChannel, self, {a1}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, game::exe::fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4, self, {a1, a2}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_00A3C1A0, game::exe::fn::network::BSP_NetworkConsoleSend_EnqueuePacket, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 XSessionJoinLocal(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D52A, game::exe::fn::network::XSessionJoinLocal, 0, {a1, a2, a3, a4, a5}); }
inline s32 XSessionLeaveLocal(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D530, game::exe::fn::network::XSessionLeaveLocal, 0, {a1, a2, a3, a4}); }
inline s32 XSessionLeaveRemote(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D536, game::exe::fn::network::XSessionLeaveRemote, 0, {a1, a2, a3, a4}); }
inline s32 XNetRandom(Word a1, Word a2) { return callVia<s32>(k3_00A4D53C, game::exe::fn::other::XNetRandom, 0, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
}
}
