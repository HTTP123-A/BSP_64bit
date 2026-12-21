#pragma once
#include "../generated_shared_layouts/xlayout772af0e_calls.h"

namespace game::xlayout772af0e::exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 function_4254B0_3(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, game::exe::fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4, self, {a1, a2}); }
inline OnlineStats* function_A4D488(Word a1) { return callVia<OnlineStats*>(k3_00A4D488, game::exe::fn::network::fn_A4D488, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 CharacterString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_00429FD0, game::exe::fn::other::BSP_CharacterString_AssignCString, self, {a1}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, game::exe::fn::network::fn_4C0FD0, self); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
inline s32 SessionMessageE4_Destruct(Word self) { return callVia<s32>(k3_004C5F10, game::exe::fn::network::BSP_SessionMessageE4_Destruct, self); }
inline Object_34* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_34*>(k3_004C6090, game::exe::fn::network::fn_4C6090, 0, {a1, a2, a3}); }
inline SessionMessage* SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_004C9780, game::exe::fn::network::BSP_SessionMessageE4_BuildSessionManager, self, {a1, a2}); }
inline s32 function_4CF800(Word self, Word a1) { return callVia<s32>(k3_004CF800, game::exe::fn::other::fn_4CF800, self, {a1}); }
inline s32 LuaOptionTables_ApplyDefaultStrings() { return callVia<s32>(k3_00626C50, game::exe::fn::luaOptionTables::applyDefaultStrings, 0); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_COUNTDOWN_Destruct(Word self) { return callVia<s32>(k3_00766550, game::exe::fn::network::BSP_SessionMessage_COUNTDOWN_Destruct, self); }
inline bool Session_AllRemotePlayersInState(Word self) { return callVia<bool>(k3_0076C560, game::exe::fn::network::BSP_Session_AllRemotePlayersInState, self); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, game::exe::fn::network::BSP_Session_HostSelectPlayer, self, {a1, a2}); }
inline s32 MMultiPlayer_ServerSendSceneScoring(Word self) { return callVia<s32>(k3_0076D1B0, game::exe::fn::network::BSP_MMultiPlayer_ServerSendSceneScoring, self); }
inline Object_8* Session_FindPlayerByXuid(Word a1, Word a2) { return callVia<Object_8*>(k3_0076D7D0, game::exe::fn::network::BSP_Session_FindPlayerByXuid, 0, {a1, a2}); }
inline s32 function_76F280(Word self) { return callVia<s32>(k3_0076F280, game::exe::fn::network::fn_76F280, self); }
inline s32 function_76F6F0(Word self, Word a1) { return callVia<s32>(k3_0076F6F0, game::exe::fn::network::fn_76F6F0, self, {a1}); }
inline s32 Session_SendMessageToSecondaryFirstPeer(Word self, Word a1) { return callVia<s32>(k3_00770AF0, game::exe::fn::planes::sendBySecondWay, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 LanHostRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00770FA0, game::exe::fn::other::BSP_LanHostRecord_CopyConstruct, self, {a1}); }
inline SessionMessage* SessionMessage_COUNTDOWN_ConstructText(Word self, Word a1, Word a2, Word a3) { return callVia<SessionMessage*>(k3_00771240, game::exe::fn::hud::BSP_SessionMessage_COUNTDOWN_ConstructText, self, {a1, a2, a3}); }
inline s32 Session_RequestPlayerReady(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00771DD0, game::exe::fn::network::BSP_Session_RequestPlayerReady, self, {a1, a2, a3}); }
inline s32 Session_ClientSendLocalScore(Word self) { return callVia<s32>(k3_00772A40, game::exe::fn::network::BSP_Session_ClientSendLocalScore, self); }
inline s32 Session_SetRemoteVoice(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00772BB0, game::exe::fn::sound::BSP_Session_SetRemoteVoice, self, {a1, a2, a3}); }
inline Object_27* function_773FD0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_27*>(k3_00773FD0, game::exe::fn::network::fn_773FD0, self, {a1, a2, a3}); }
inline s32 VoiceMuteTable_Remove(Word self, Word a1, Word a2) { return callVia<s32>(k3_00778690, game::exe::fn::sound::BSP_VoiceMuteTable_Remove, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
inline s32 GamePeerRows_RemovePeer(Word self, Word a1) { return callVia<s32>(k3_00786BE0, game::exe::fn::network::BSP_GamePeerRows_RemovePeer, self, {a1}); }
inline s32 debrief_bringup(Word self, Word a1) { return callVia<s32>(k3_00920A20, game::exe::fn::other::debrief_bringup_00920a20, self, {a1}); }
}
