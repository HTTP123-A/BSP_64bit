// xnetworka39c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka39c50e_types.h"

namespace game::xnetworka39c50e {
constexpr u32 kImport_xlive_1082 = 0xCE2678;   // import
constexpr u32 kTable_BSP = 0xD23BC0;   // table of functions
constexpr u32 kText_Invite = 0xD23C20;   // "Invite"
constexpr u32 kText_ONLINE_Client_Join_Local_Player_s = 0xD23E0C;   // "  --  ONLINE  --  Client Join Local Player %s"
constexpr u32 kText_ONLINE_Client_Remove_Local_Player = 0xD23E3C;   // "  --  ONLINE  --  Client Remove Local Player"
constexpr u32 kText_ONLINE_Client_Remove_Remote_Player_llx = 0xD23EC4;   // "  --  ONLINE  --  Client Remove Remote Player %llx "
inline s32& g_E08898 = global<s32>(0xE08898);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
inline WideString& g_E1953C = global<WideString>(0xE1953C);
inline Ref<Object_6>& g_F8A2FC = global<Ref<Object_6>>(0xF8A2FC);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NetworkConsoleBase_HandlePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39060, 0xA39060, self, {a1, a2, a3, a4}); }
inline s32 cNetworkConsole_OpenSockets(Word self) { return callVia<s32>(k3_00A39300, 0xA39300, self); }
inline s32 cNetworkConsole_RegisterKey(Word self) { return callVia<s32>(k3_00A39480, 0xA39480, self); }
inline s32 cNetworkConsole_UnregisterKey(Word self) { return callVia<s32>(k3_00A394C0, 0xA394C0, self); }
inline s32 cNetworkConsole_CloseSockets(Word self) { return call<s32>(0xA39500, self); }
inline s32 function_A39550(Word self) { return callVia<s32>(k3_00A39550, 0xA39550, self); }
inline s32 cNetworkClient_DeleteSession(Word self) { return call<s32>(0xA397D0, self); }
inline s32 cNetworkClient_EnumerateLanServers(Word self) { return call<s32>(0xA39900, self); }
inline s32 cNetworkClient_LeaveLocalPlayer(Word self) { return call<s32>(0xA39CC0, self); }
inline WideString* WideString_AssignCString(Word self, Word a1) { return callVia<WideString*>(k3_00A3A0C0, 0xA3A0C0, self, {a1}); }
inline s32 WideString_AssignPadded(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A3A110, 0xA3A110, self, edx_); }
inline s32 NetworkConsoleSend_SetOption150(Word self, Word a1) { return callVia<s32>(k3_00A3AC80, 0xA3AC80, self, {a1}); }
inline s32 NetworkConsoleSend_RegisterSocket(Word self, Word a1, Word a2) { return call<s32>(0xA3B7F0, self, {a1, a2}); }
inline s32 NetworkConsoleSend_ActivateFirstFreeChannel(Word self, Word a1) { return call<s32>(0xA3BAA0, self, {a1}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, 0xA3BBB0, self, {a1, a2}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0xA3C1A0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, 0xA3EB00, self); return bothWords(); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 XSessionJoinLocal(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D52A, 0, {a1, a2, a3, a4, a5}); }
inline s32 XSessionLeaveLocal(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D530, 0, {a1, a2, a3, a4}); }
inline s32 XSessionLeaveRemote(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D536, 0, {a1, a2, a3, a4}); }
inline s32 XNetRandom(Word a1, Word a2) { return call<s32>(0xA4D53C, 0, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, 0x4C53E0, self, {a1, a2}); }
}
}
