#pragma once
#include "../generated_shared_layouts/xlayout774dc0e_calls.h"

namespace game::xlayout774dc0e::exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline bool SessionFilter_ReadRankSetting(Word self) { return callVia<bool>(k3_00574050, game::exe::fn::network::BSP_SessionFilter_ReadRankSetting, self); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_VOICEDATA_Destruct(Word self) { return callVia<s32>(k3_007674C0, game::exe::fn::sound::BSP_SessionMessage_VOICEDATA_Destruct, self); }
inline s32 Session_UpdateTransport(Word self, Word a1) { return callVia<s32>(k3_0076AA00, game::exe::fn::network::BSP_Session_UpdateTransport, self, {a1}); }
inline s32 Session_DrainMessageQueue(Word self) { return callVia<s32>(k3_0076C600, game::exe::fn::network::BSP_Session_DrainMessageQueue, self); }
inline Object_4* Session_FindPlayerByXuid(Word a1, Word a2) { return callVia<Object_4*>(k3_0076D7D0, game::exe::fn::network::BSP_Session_FindPlayerByXuid, 0, {a1, a2}); }
inline s32 function_76E850(Word self) { return callVia<s32>(k3_0076E850, game::exe::fn::network::fn_76E850, self); }
inline s32 Session_FlushOutboundStep(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076FFC0, game::exe::fn::network::BSP_Session_FlushOutboundStep, self, {a1, a2}); }
inline s32 Session_UpdateClientClockScale(Word self) { return callVia<s32>(k3_007700E0, game::exe::fn::network::BSP_Session_UpdateClientClockScale, self); }
inline s32 Session_HostRemovePeerPlayer(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::network::BSP_Session_HostRemovePeerPlayer, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Session_SendToUnmutedPlayers(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00770C50, game::exe::fn::network::BSP_Session_SendToUnmutedPlayers, self, {a1, a2, a3, a4}); }
inline s32 Session_SendToTeamUnmuted(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00770D40, game::exe::fn::network::BSP_Session_SendToTeamUnmuted, self, {a1, a2, a3, a4, a5}); }
inline s32 Session_HostRefreshScene(Word self, Word a1) { return callVia<s32>(k3_007717A0, game::exe::fn::network::BSP_Session_HostRefreshScene, self, {a1}); }
inline s32 Session_OnPeerRemoved(Word self, Word a1) { return callVia<s32>(k3_00772EC0, game::exe::fn::network::BSP_Session_OnPeerRemoved, self, {a1}); }
inline s32 function_773740(Word self, Word a1) { return callVia<s32>(k3_00773740, game::exe::fn::other::fn_773740, self, {a1}); }
inline s32 function_774150(Word self, Word a1) { return callVia<s32>(k3_00774150, game::exe::fn::network::fn_774150, self, {a1}); }
inline s32 Session_OnPeerAdded(Word self, Word a1) { return callVia<s32>(k3_00774AB0, game::exe::fn::network::BSP_Session_OnPeerAdded, self, {a1}); }
inline SessionMessage* SessionMessage_VOICEDATA_ConstructFromPacket(Word self, Word a1) { return callVia<SessionMessage*>(k3_00774DC0, game::exe::fn::sound::BSP_SessionMessage_VOICEDATA_ConstructFromPacket, self, {a1}); }
inline Object_10* function_774F40(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callVia<Object_10*>(k3_00774F40, game::exe::fn::network::fn_774F40, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 MMultiPlayer_ServerAddPlayer(Word self, Word a1) { return callVia<s32>(k3_007752D0, game::exe::fn::network::BSP_MMultiPlayer_ServerAddPlayer, self, {a1}); }
inline s32 PeerManager_PumpMessageQueues(Word self) { return callVia<s32>(k3_00776230, game::exe::fn::network::BSP_PeerManager_PumpMessageQueues, self); }
inline s32 Session_PumpReceiveQueue(Word self) { return callVia<s32>(k3_00777850, game::exe::fn::network::BSP_Session_PumpReceiveQueue, self); }
inline s32 Session_PumpStep(Word self, Word a1) { return callVia<s32>(k3_00778450, game::exe::fn::network::BSP_Session_PumpStep, self, {a1}); }
inline s32 MNetworkServer_KickTimedOutPeers(Word self, Word a1) { return callVia<s32>(k3_00784C40, game::exe::fn::network::BSP_MNetworkServer_KickTimedOutPeers, self, {a1}); }
inline s32 MNetworkClient_CheckServerSilence(Word self, Word a1) { return callVia<s32>(k3_007850E0, game::exe::fn::network::BSP_MNetworkClient_CheckServerSilence, self, {a1}); }
inline s32 MNetworkClient_MergePendingHosts(Word self) { return callVia<s32>(k3_00785CC0, game::exe::fn::network::BSP_MNetworkClient_MergePendingHosts, self); }
inline s32 PlayerRecord_StampVoiceTime(Word self, Word a1) { return callVia<s32>(k3_007F7490, game::exe::fn::sound::BSP_PlayerRecord_StampVoiceTime, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, game::exe::fn::other::BSP_GameSettings_GetLanguageName, self); }
}
