// xnetworka39480e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka39480e_types.h"

namespace game::xnetworka39480e {
constexpr u32 kTable_BSP = 0xD23BC0;   // table of functions
constexpr u32 kText_EnumeratingServers_d_LastErrorCode_d = 0xD23D74;   // "EnumeratingServers %d, LastErrorCode: %d"
constexpr u32 kText_GameFound_HA_d_d_d_d_BCA_d_d_d_d = 0xD23D40;   // " GameFound - HA: %d.%d.%d.%d (BCA: %d.%d.%d.%d )"
constexpr u32 kText_Invite = 0xD23C20;   // "Invite"
constexpr u32 kText_NETWORK_CLIENT_SessionDelete = 0xD23CA8;   // "NETWORK: CLIENT --- SessionDelete"
constexpr u32 kText_NETWORK_CLIENT_SessionDeleted = 0xD23C54;   // "NETWORK: CLIENT --- SessionDeleted"
constexpr u32 kText_ONLINE_Client_Join_Remote_Player_llx_s = 0xD23BE8;   // "  --  ONLINE  --  Client Join Remote Player %llx   %s"
constexpr u32 kText_ONLINE____Client_Session_hiba_x_x_x = 0xD23C28;   // "__ ONLINE __ Client Session hiba %x %x %x"
constexpr u32 kText_ONLINE_cNetworkClient_SessionEnd = 0xD23C78;   // "  --  ONLINE  --  cNetworkClient  SessionEnd"
constexpr u32 kText_cNetworkClient_Connect_XSessionCreate = 0xD23DDC;   // "cNetworkClient::Connect() --> XSessionCreate"
constexpr u32 kText_ki_a_franc_kuldozget_nekem_csomagokat_a = 0xD23DA0;   // "ki a franc kuldozget nekem csomagokat a szerveren kivul???"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_25>& g_F8A2FC = global<Ref<Object_25>>(0xF8A2FC);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_27>& g_1090AB0 = global<Ref<Object_27>>(0x1090AB0);
namespace exe {
inline s32 function_4254B0_0(Word eax_) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {}); }
inline s32 function_4254B0_1(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_4254B0_9(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 cNetworkConsole_Construct(Word self) { return callVia<s32>(k3_00A390E0, 0xA390E0, self); }
inline s32 SessionTransport_EnqueueNormal(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39160, 0xA39160, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_RecvFromLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C080, 0xA3C080, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_SendToLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C140, 0xA3C140, self, {a1, a2, a3, a4}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 function_A4D3F2(Word a1, Word a2, Word a3) { return call<s32>(0xA4D3F2, 0, {a1, a2, a3}); }
inline s32 function_A4D422(Word a1) { return call<s32>(0xA4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D488(Word a1) { return call<s32>(0xA4D488, 0, {a1}); }
inline s32 function_A4D494(Word a1) { return call<s32>(0xA4D494, 0, {a1}); }
inline s32 function_A4D4A6(Word a1) { return call<s32>(0xA4D4A6, 0, {a1}); }
inline s32 XSocketWSAGetLastError() { return call<s32>(0xA4D4E8, 0); }
inline s32 XNetRegisterKey(Word a1, Word a2) { return call<s32>(0xA4D4F4, 0, {a1, a2}); }
inline s32 XNetCreateKey(Word a1, Word a2) { return call<s32>(0xA4D4FA, 0, {a1, a2}); }
inline s32 XSessionStart(Word a1, Word a2, Word a3) { return call<s32>(0xA4D50C, 0, {a1, a2, a3}); }
inline s32 XSessionEnd(Word a1, Word a2) { return call<s32>(0xA4D512, 0, {a1, a2}); }
inline s32 XSessionJoinRemote(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D518, 0, {a1, a2, a3, a4, a5}); }
inline s32 XSessionDelete(Word a1, Word a2) { return call<s32>(0xA4D51E, 0, {a1, a2}); }
inline s32 XSessionCreate(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xA4D524, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4}); }
}
}
