#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h777850_types.h"

namespace game::h777850 {
constexpr u32 kText_multi_msg_s_from_tick_d_is_dropped_in_ga = game::exe::var::text::multi_msg_s_from_tick_d_is_dropped_in_ga;   // " multi msg (%s) from tick (%d) is dropped in gamestate (%d) just because"
inline s32* const table_E0AB68 = &global<s32>(game::exe::var::data::data_E0AB68);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_9>& g_E198AC = global<Ref<Object_9>>(game::exe::var::menus::main);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(game::exe::var::data::data_E1AED4);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
inline s32& g_F89B3C = global<s32>(game::exe::var::units::spawnManager);
inline Ref<Session>& g_F8A0C4 = global<Ref<Session>>(game::exe::var::missionEvents);
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(game::exe::var::networkSession);
inline Ref<MusicDirector>& g_F8BBCC = global<Ref<MusicDirector>>(game::exe::var::mission::dialogs);
namespace exe {
inline s32 Session_SpawnPlayerVehicles(Word self) { return callVia<s32>(k3_00A38DA0, game::exe::fn::session::spawnPlayerVehicles, self); }
inline s32 MusicDirector_SetLevel(Word self, Word a1) { return callVia<s32>(k3_00A788A0, game::exe::fn::sound::BSP_MusicDirector_SetLevel, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 log(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 SessionMessage_StartDialog_Apply(Word self, Word a1) { return callVia<s32>(k3_00451E50, game::exe::fn::network::BSP_SessionMessage_StartDialog_Apply, self, {a1}); }
inline s32 Game_EnterMissionState(Word self) { return callVia<s32>(k3_004DA6C0, game::exe::fn::script::BSP_Game_EnterMissionState, self); }
inline s32 TacticalLibrary_ReceiveDlcList(Word self, Word a1) { return callVia<s32>(k3_0050A820, game::exe::fn::other::BSP_TacticalLibrary_ReceiveDlcList, self, {a1}); }
inline s32 MultiGameLobby_CheckSettingsChanged(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_CheckSettingsChanged, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MessageManager_LoadMessageMap(Word self, Word a1, Word a2) { return callVia<s32>(k3_00706760, game::exe::fn::messageManager::loadMessageMap, self, {a1, a2}); }
inline s32 MissionNarrative_ApplyMissionInfoMessage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_MissionNarrative_ApplyMissionInfoMessage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MetricsSystem_SetSessionId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00753350, game::exe::fn::network::BSP_MetricsSystem_SetSessionId, self, {a1, a2}); }
inline s32 MetricsSystem_ReportMissionStart(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_MetricsSystem_ReportMissionStart, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_ApplyServerInfo(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A7B0, game::exe::fn::network::BSP_Session_ApplyServerInfo, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamPathPointProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A870, game::exe::fn::network::BSP_Session_ReceiveMovCamPathPointProperty, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamAddInterpolator(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A8A0, game::exe::fn::network::BSP_Session_ReceiveMovCamAddInterpolator, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamDeviationFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A940, game::exe::fn::network::BSP_Session_ReceiveMovCamDeviationFactor, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamBlackBar(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A970, game::exe::fn::network::BSP_Session_ReceiveMovCamBlackBar, self, {a1, a2}); }
inline s32 Session_ReceiveMyPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C7B0, game::exe::fn::network::BSP_Session_ReceiveMyPlayer, self, {a1, a2}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, game::exe::fn::network::BSP_Session_HostSelectPlayer, self, {a1, a2}); }
inline s32 Session_ReceiveReadyPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CAF0, game::exe::fn::network::BSP_Session_ReceiveReadyPlayer, self, {a1, a2}); }
inline s32 Session_ReceivePlayerUnlockUnit(Word self, Word a1) { return callVia<s32>(k3_0076CB30, game::exe::fn::network::BSP_Session_ReceivePlayerUnlockUnit, self, {a1}); }
inline s32 Session_ReceiveAiEnable(Word self, Word a1) { return callVia<s32>(k3_0076CC20, game::exe::fn::network::BSP_Session_ReceiveAiEnable, self, {a1}); }
inline s32 Session_ReceiveAiSkillLevel(Word self, Word a1) { return callVia<s32>(k3_0076CCD0, game::exe::fn::network::BSP_Session_ReceiveAiSkillLevel, self, {a1}); }
inline s32 Session_ReceiveConnState(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CD20, game::exe::fn::network::BSP_Session_ReceiveConnState, self, {a1, a2}); }
inline s32 Session_ReceiveCounter(Word self, Word a1) { return callVia<s32>(k3_0076CEA0, game::exe::fn::network::BSP_Session_ReceiveCounter, self, {a1}); }
inline s32 SessionMessage4D_ReceivePendingSelection(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CFD0, game::exe::fn::network::BSP_SessionMessage4D_ReceivePendingSelection, self, {a1, a2}); }
inline s32 Session_ReceiveSceneLoad(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D030, game::exe::fn::network::BSP_Session_ReceiveSceneLoad, self, {a1, a2}); }
inline s32 Session_HostReceiveSceneLoaded(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D090, game::exe::fn::network::BSP_Session_HostReceiveSceneLoaded, self, {a1, a2}); }
inline s32 Session_ReceiveGameClosed(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D0E0, game::exe::fn::network::BSP_Session_ReceiveGameClosed, self, {a1, a2}); }
inline s32 Session_HostReceiveQuit(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D140, game::exe::fn::network::BSP_Session_HostReceiveQuit, self, {a1, a2}); }
inline s32 Session_ReceiveKicked(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D170, game::exe::fn::network::BSP_Session_ReceiveKicked, self, {a1, a2}); }
inline s32 Session_HostReceiveSceneTerm(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D260, game::exe::fn::network::BSP_Session_HostReceiveSceneTerm, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamHandModeTargeted(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D420, game::exe::fn::ai::BSP_Session_ReceiveMovCamHandModeTargeted, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamNewAddPosition(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D760, game::exe::fn::network::BSP_Session_ReceiveMovCamNewAddPosition, self, {a1, a2}); }
inline s32 Session_ClientReceiveAddRemoteVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D840, game::exe::fn::sound::BSP_Session_ClientReceiveAddRemoteVoice, self, {a1, a2}); }
inline s32 Session_ClientReceiveRemoveRemoteVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D890, game::exe::fn::sound::BSP_Session_ClientReceiveRemoveRemoteVoice, self, {a1, a2}); }
inline s32 Session_ReceiveMuteRemoteVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D8E0, game::exe::fn::sound::BSP_Session_ReceiveMuteRemoteVoice, self, {a1, a2}); }
inline s32 Session_ReceiveVoiceData(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D9C0, game::exe::fn::sound::BSP_Session_ReceiveVoiceData, self, {a1, a2}); }
inline s32 Session_ReceiveVoiceChange(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076DA10, game::exe::fn::sound::BSP_Session_ReceiveVoiceChange, self, {a1, a2}); }
inline s32 Session_ReceiveSceneName(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076E710, game::exe::fn::network::BSP_Session_ReceiveSceneName, self, {a1, a2}); }
inline s32 Session_ReceiveBlackout(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076F4C0, game::exe::fn::network::BSP_Session_ReceiveBlackout, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamRefPosPolar(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076F560, game::exe::fn::network::BSP_Session_ReceiveMovCamRefPosPolar, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamRefPosRadius(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076F630, game::exe::fn::network::BSP_Session_ReceiveMovCamRefPosRadius, self, {a1, a2}); }
inline s32 Session_ClientApplySelectPlayer(Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_Session_ClientApplySelectPlayer, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_ReceivePlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770850, game::exe::fn::render::BSP_Session_ReceivePlayerSurrender, self, {a1, a2}); }
inline s32 Session_ShowChatText(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::hud::BSP_Session_ShowChatText, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 Session_ReceiveCountdown(Word self, Word a1, Word a2) { return callVia<s32>(k3_007709C0, game::exe::fn::network::BSP_Session_ReceiveCountdown, self, {a1, a2}); }
inline s32 Session_HostRefreshScene(Word self, Word a1) { return callVia<s32>(k3_007717A0, game::exe::fn::network::BSP_Session_HostRefreshScene, self, {a1}); }
inline s32 Session_SwapSlotRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771990, game::exe::fn::network::BSP_Session_SwapSlotRequest, self, {a1, a2}); }
inline s32 Session_SwapSlotAccept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771AC0, game::exe::fn::network::BSP_Session_SwapSlotAccept, self, {a1, a2}); }
inline s32 Session_SwapSlotRefuse(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771CC0, game::exe::fn::network::BSP_Session_SwapSlotRefuse, self, {a1, a2}); }
inline s32 Session_ReceiveLetsPlay(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771FC0, game::exe::fn::network::BSP_Session_ReceiveLetsPlay, self, {a1, a2}); }
inline s32 Session_ReceiveChat(Word self, Word a1, Word a2) { return callVia<s32>(k3_007722E0, game::exe::fn::network::BSP_Session_ReceiveChat, self, {a1, a2}); }
inline s32 Session_ReceiveSceneIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_007724A0, game::exe::fn::network::BSP_Session_ReceiveSceneIndex, self, {a1, a2}); }
inline s32 Session_ClientCheckSceneLoad(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772710, game::exe::fn::network::BSP_Session_ClientCheckSceneLoad, self, {a1, a2}); }
inline s32 Session_ReceiveEndScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772990, game::exe::fn::network::BSP_Session_ReceiveEndScene, self, {a1, a2}); }
inline s32 Session_ServerReceiveAddRemoteVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772D20, game::exe::fn::sound::BSP_Session_ServerReceiveAddRemoteVoice, self, {a1, a2}); }
inline s32 Session_ServerReceiveRemoveRemoteVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772D80, game::exe::fn::sound::BSP_Session_ServerReceiveRemoveRemoteVoice, self, {a1, a2}); }
inline s32 Session_ReceiveAddPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00773120, game::exe::fn::network::BSP_Session_ReceiveAddPlayer, self, {a1, a2}); }
inline s32 Session_ReceiveRemovePlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00773420, game::exe::fn::network::BSP_Session_ReceiveRemovePlayer, self, {a1, a2}); }
inline s32 Session_ReceiveSessionManager(Word self, Word a1, Word a2) { return callVia<s32>(k3_007746F0, game::exe::fn::network::BSP_Session_ReceiveSessionManager, self, {a1, a2}); }
inline s32 Session_ReceiveHint(Word self, Word a1) { return callVia<s32>(k3_00777820, game::exe::fn::network::BSP_Session_ReceiveHint, self, {a1}); }
inline s32 Session_DispatchQueuedMessage(Word edx_, Word a1) { return callRegistersVia<s32>(k3_00780670, game::exe::fn::network::BSP_Session_DispatchQueuedMessage, 0, edx_, {a1}); }
inline s32 GamePeer_FlushMatchingRecords(Word self) { return callVia<s32>(k3_007849C0, game::exe::fn::network::BSP_GamePeer_FlushMatchingRecords, self); }
inline s32 PlayerRecord_SetSceneCheckResult(Word self, Word a1) { return callVia<s32>(k3_007F7460, game::exe::fn::other::BSP_PlayerRecord_SetSceneCheckResult, self, {a1}); }
inline s32 PlayerRecord_SetCameraState(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007F7C60, game::exe::fn::camera::BSP_PlayerRecord_SetCameraState, self, {a1, a2, a3, a4, a5}); }
inline s32 Session_ReceiveMessageE3(Word self) { return callVia<s32>(k3_007F8210, game::exe::fn::network::BSP_Session_ReceiveMessageE3, self); }
inline s32 Stationary_ApplyStateMessage(Word self) { return callVia<s32>(k3_0084EC10, game::exe::fn::other::BSP_Stationary_ApplyStateMessage, self); }
inline s32 ObjectiveSync_DispatchReceived(Word self) { return callVia<s32>(k3_008E2390, game::exe::fn::script::BSP_ObjectiveSync_DispatchReceived, self); }
inline s32 MapPing_HandleReceived(Word self) { return callVia<s32>(k3_008E2DA0, game::exe::fn::other::BSP_MapPing_HandleReceived, self); }
inline s32 PowerUpManager_OnPowerupBindingMessage(Word self, Word a1) { return callVia<s32>(k3_008E6D30, game::exe::fn::camera::BSP_PowerUpManager_OnPowerupBindingMessage, self, {a1}); }
inline s32 PowerUpManager_OnPowerupEffectMessage(Word self, Word a1) { return callVia<s32>(k3_008EA4E0, game::exe::fn::other::BSP_PowerUpManager_OnPowerupEffectMessage, self, {a1}); }
inline s32 PowerUpManager_OnPowerupMessage(Word self, Word a1) { return callVia<s32>(k3_008EE020, game::exe::fn::other::BSP_PowerUpManager_OnPowerupMessage, self, {a1}); }
inline s32 ObjectiveListsMessage_Apply(Word self) { return callVia<s32>(k3_009105F0, game::exe::fn::script::BSP_ObjectiveListsMessage_Apply, self); }
inline s32 ScoreSyncMessage_Apply(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ScoreSyncMessage_Apply, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 spawn_manager_handle_message(Word self, Word a1, Word a2) { return callVia<s32>(k3_0094B600, game::exe::fn::other::spawn_manager_handle_message_0094b600, self, {a1, a2}); }
inline s32 Session_HandleHitFeedbackMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0096F090, game::exe::fn::network::BSP_Session_HandleHitFeedbackMessage, self, {a1, a2}); }
inline s32 WarningManager_ReportCommandBuilding(Word self, Word a1, Word a2) { return callVia<s32>(k3_00978A70, game::exe::fn::other::BSP_WarningManager_ReportCommandBuilding, self, {a1, a2}); }
inline s32 Session_HandleWarningStringMessage(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_Session_HandleWarningStringMessage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
