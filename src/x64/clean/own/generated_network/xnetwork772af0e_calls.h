// xnetwork772af0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork772af0e_types.h"

namespace game::xnetwork772af0e {
constexpr u32 kTable_SessionMessage38 = 0xD0323C;   // table of functions
constexpr u32 kTable_SessionMessage39 = 0xD03250;   // table of functions
constexpr u32 kText_ONLINE_SESSION_MANAGER_PlayerIndex_d_Sta = 0xD03BF4;   // " - - ONLINE - - SESSION_MANAGER PlayerIndex %d, State  %d"
constexpr u32 kText_P2P_VOICE___ServerReceiveAddRemoteVoice = 0xD03B48;   // "__P2P_VOICE__   ServerReceiveAddRemoteVoice"
constexpr u32 kText_P2P_VOICE___ServerReceiveRemoveRemoteVoi = 0xD03B74;   // "__P2P_VOICE__   ServerReceiveRemoveRemoteVoice"
constexpr u32 kText_Remove_Empty_Peer = 0xD03BAC;   // "Remove Empty Peer!"
constexpr u32 kText_Remove_Valid_Peer = 0xD03BC0;   // "Remove Valid Peer!"
constexpr u32 kText_bL = 0xCE7608;   // "`bL"
constexpr u32 kText_x_UnregisterKey_remove_peer = 0xD03BD4;   // "%x UnregisterKey remove peer"
inline Ref<OnlineStats>& g_E188A8 = global<Ref<OnlineStats>>(0xE188A8);
inline Ref<Object_15>& g_F8A2FC = global<Ref<Object_15>>(0xF8A2FC);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, 0xA3BBB0, self, {a1, a2}); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline OnlineStats* function_A4D488(Word a1) { return call<OnlineStats*>(0xA4D488, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 function_429390(Word self) { return callVia<s32>(k3_00429390, 0x429390, self); }
inline s32 CharacterString_AssignCString(Word self, Word a1) { return call<s32>(0x429FD0, self, {a1}); }
inline s32 function_42A000() { return callVia<s32>(k3_0042A000, 0x42A000, 0); }
inline s32 OnlineStats_WriteSessionStats(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0x4C04C0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, 0x4C0FD0, self); }
inline s32 function_4C1F70(Word self) { return call<s32>(0x4C1F70, self); }
inline s32 SessionMessageE4_Destruct(Word self) { return callVia<s32>(k3_004C5F10, 0x4C5F10, self); }
inline Object_34* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_34*>(k3_004C6090, 0x4C6090, 0, {a1, a2, a3}); }
inline SessionMessage* SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_004C9780, 0x4C9780, self, {a1, a2}); }
inline s32 function_4CF800(Word self, Word a1) { return call<s32>(0x4CF800, self, {a1}); }
inline s32 LuaOptionTables_ApplyDefaultStrings() { return call<s32>(0x626C50, 0); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_COUNTDOWN_Destruct(Word self) { return callVia<s32>(k3_00766550, 0x766550, self); }
inline bool Session_AllRemotePlayersInState(Word self) { return callVia<bool>(k3_0076C560, 0x76C560, self); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, 0x76C840, self, {a1, a2}); }
inline s32 MMultiPlayer_ServerSendSceneScoring(Word self) { return call<s32>(0x76D1B0, self); }
inline Object_8* Session_FindPlayerByXuid(Word a1, Word a2) { return callVia<Object_8*>(k3_0076D7D0, 0x76D7D0, 0, {a1, a2}); }
inline Object_38* function_76EA10(Word a1, Word a2, Word a3) { return call<Object_38*>(0x76EA10, 0, {a1, a2, a3}); }
inline s32 function_76EB40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0076EB40, 0x76EB40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_76F280(Word self) { return callVia<s32>(k3_0076F280, 0x76F280, self); }
inline s32 function_76F6F0(Word self, Word a1) { return call<s32>(0x76F6F0, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, 0x770AF0, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 LanHostRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x770FA0, self, {a1}); }
inline SessionMessage* SessionMessage_COUNTDOWN_ConstructText(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage*>(k3_00771240, 0x771240, self, {a1, a2, a3}); }
inline s32 MMultiPlayer_SetMuted(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x771630, self, {a1, a2, a3}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, 0x771DD0, self, {a1, a2, a3}); }
inline s32 Session_ClientSendLocalScore(Word self) { return callVia<s32>(k3_00772A40, 0x772A40, self); }
inline s32 Session_SetRemoteVoice(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x772BB0, self, {a1, a2, a3}); }
inline s32 function_773600(Word self, Word a1) { return call<s32>(0x773600, self, {a1}); }
inline Object_27* function_773FD0(Word self, Word a1, Word a2, Word a3) { return call<Object_27*>(0x773FD0, self, {a1, a2, a3}); }
inline s32 VoiceMuteTable_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00778620, 0x778620, self, {a1, a2}); }
inline s32 VoiceMuteTable_Remove(Word self, Word a1, Word a2) { return callVia<s32>(k3_00778690, 0x778690, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, 0x7848F0, self); }
inline s32 GamePeerRows_AddPeer(Word self, Word a1) { return call<s32>(0x7864E0, self, {a1}); }
inline s32 GamePeerRows_RemovePeer(Word self, Word a1) { return call<s32>(0x786BE0, self, {a1}); }
inline s32 debrief_bringup(Word self, Word a1) { return call<s32>(0x920A20, self, {a1}); }
}
}
