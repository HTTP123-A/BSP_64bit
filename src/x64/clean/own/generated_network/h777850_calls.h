#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h777850_types.h"

namespace game::h777850 {
constexpr u32 kText_multi_msg_s_from_tick_d_is_dropped_in_ga = 0xD03868;   // " multi msg (%s) from tick (%d) is dropped in gamestate (%d) just because"
inline s32* const table_E0AB68 = &global<s32>(0xE0AB68);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_9>& g_E198AC = global<Ref<Object_9>>(0xE198AC);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(0xE1AED4);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
inline s32& g_F89B3C = global<s32>(0xF89B3C);
inline Ref<Session>& g_F8A0C4 = global<Ref<Session>>(0xF8A0C4);
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(0xF8A2FC);
inline Ref<MusicDirector>& g_F8BBCC = global<Ref<MusicDirector>>(0xF8BBCC);
namespace exe {
inline s32 Session_SpawnPlayerVehicles(Word self) { return call<s32>(0xA38DA0, self); }
inline s32 MusicDirector_SetLevel(Word self, Word a1) { return callVia<s32>(k3_00A788A0, 0xA788A0, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 log(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4254B0, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 SessionMessage_StartDialog_Apply(Word self, Word a1) { return call<s32>(0x451E50, self, {a1}); }
inline s32 Game_EnterMissionState(Word self) { return callVia<s32>(k3_004DA6C0, 0x4DA6C0, self); }
inline s32 TacticalLibrary_ReceiveDlcList(Word self, Word a1) { return callVia<s32>(k3_0050A820, 0x50A820, self, {a1}); }
inline s32 MultiGameLobby_CheckSettingsChanged(Word self, Word ebx_) { return callWith<s32>(0x5E50D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MessageManager_LoadMessageMap(Word self, Word a1, Word a2) { return callVia<s32>(k3_00706760, 0x706760, self, {a1, a2}); }
inline s32 MissionNarrative_ApplyMissionInfoMessage(Word self, Word ebx_) { return callWith<s32>(0x734DB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MetricsSystem_SetSessionId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00753350, 0x753350, self, {a1, a2}); }
inline s32 MetricsSystem_ReportMissionStart(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x753810, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_ApplyServerInfo(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A7B0, 0x76A7B0, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamPathPointProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A870, 0x76A870, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamAddInterpolator(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A8A0, 0x76A8A0, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamDeviationFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A940, 0x76A940, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamBlackBar(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A970, 0x76A970, self, {a1, a2}); }
inline s32 Session_ReceiveMyPlayer(Word self, Word a1, Word a2) { return call<s32>(0x76C7B0, self, {a1, a2}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, 0x76C840, self, {a1, a2}); }
inline s32 Session_ReceiveReadyPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CAF0, 0x76CAF0, self, {a1, a2}); }
inline s32 Session_ReceivePlayerUnlockUnit(Word self, Word a1) { return callVia<s32>(k3_0076CB30, 0x76CB30, self, {a1}); }
inline s32 Session_ReceiveAiEnable(Word self, Word a1) { return callVia<s32>(k3_0076CC20, 0x76CC20, self, {a1}); }
inline s32 Session_ReceiveAiSkillLevel(Word self, Word a1) { return callVia<s32>(k3_0076CCD0, 0x76CCD0, self, {a1}); }
inline s32 Session_ReceiveConnState(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076CD20, 0x76CD20, self, {a1, a2}); }
inline s32 Session_ReceiveCounter(Word self, Word a1) { return call<s32>(0x76CEA0, self, {a1}); }
inline s32 SessionMessage4D_ReceivePendingSelection(Word self, Word a1, Word a2) { return call<s32>(0x76CFD0, self, {a1, a2}); }
inline s32 Session_ReceiveSceneLoad(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D030, 0x76D030, self, {a1, a2}); }
inline s32 Session_HostReceiveSceneLoaded(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D090, 0x76D090, self, {a1, a2}); }
inline s32 Session_ReceiveGameClosed(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D0E0, 0x76D0E0, self, {a1, a2}); }
inline s32 Session_HostReceiveQuit(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D140, 0x76D140, self, {a1, a2}); }
inline s32 Session_ReceiveKicked(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D170, 0x76D170, self, {a1, a2}); }
inline s32 Session_HostReceiveSceneTerm(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D260, 0x76D260, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamHandModeTargeted(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D420, 0x76D420, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamNewAddPosition(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D760, 0x76D760, self, {a1, a2}); }
inline s32 Session_ClientReceiveAddRemoteVoice(Word self, Word a1, Word a2) { return call<s32>(0x76D840, self, {a1, a2}); }
inline s32 Session_ClientReceiveRemoveRemoteVoice(Word self, Word a1, Word a2) { return call<s32>(0x76D890, self, {a1, a2}); }
inline s32 Session_ReceiveMuteRemoteVoice(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D8E0, 0x76D8E0, self, {a1, a2}); }
inline s32 Session_ReceiveVoiceData(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076D9C0, 0x76D9C0, self, {a1, a2}); }
inline s32 Session_ReceiveVoiceChange(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076DA10, 0x76DA10, self, {a1, a2}); }
inline s32 Session_ReceiveSceneName(Word self, Word a1, Word a2) { return call<s32>(0x76E710, self, {a1, a2}); }
inline s32 Session_ReceiveBlackout(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076F4C0, 0x76F4C0, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamRefPosPolar(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076F560, 0x76F560, self, {a1, a2}); }
inline s32 Session_ReceiveMovCamRefPosRadius(Word self, Word a1, Word a2) { return call<s32>(0x76F630, self, {a1, a2}); }
inline s32 Session_ClientApplySelectPlayer(Word ebx_, Word a1, Word a2) { return callWith<s32>(0x7705A0, {{&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_ReceivePlayerSurrender(Word self, Word a1, Word a2) { return call<s32>(0x770850, self, {a1, a2}); }
inline s32 Session_ShowChatText(Word self, Word edi_, Word a1, Word a2) { return callWith<s32>(0x7708E0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1, a2}); }
inline s32 Session_ReceiveCountdown(Word self, Word a1, Word a2) { return callVia<s32>(k3_007709C0, 0x7709C0, self, {a1, a2}); }
inline s32 Session_HostRefreshScene(Word self, Word a1) { return callVia<s32>(k3_007717A0, 0x7717A0, self, {a1}); }
inline s32 Session_SwapSlotRequest(Word self, Word a1, Word a2) { return call<s32>(0x771990, self, {a1, a2}); }
inline s32 Session_SwapSlotAccept(Word self, Word a1, Word a2) { return call<s32>(0x771AC0, self, {a1, a2}); }
inline s32 Session_SwapSlotRefuse(Word self, Word a1, Word a2) { return call<s32>(0x771CC0, self, {a1, a2}); }
inline s32 Session_ReceiveLetsPlay(Word self, Word a1, Word a2) { return call<s32>(0x771FC0, self, {a1, a2}); }
inline s32 Session_ReceiveChat(Word self, Word a1, Word a2) { return callVia<s32>(k3_007722E0, 0x7722E0, self, {a1, a2}); }
inline s32 Session_ReceiveSceneIndex(Word self, Word a1, Word a2) { return call<s32>(0x7724A0, self, {a1, a2}); }
inline s32 Session_ClientCheckSceneLoad(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772710, 0x772710, self, {a1, a2}); }
inline s32 Session_ReceiveEndScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_00772990, 0x772990, self, {a1, a2}); }
inline s32 Session_ServerReceiveAddRemoteVoice(Word self, Word a1, Word a2) { return call<s32>(0x772D20, self, {a1, a2}); }
inline s32 Session_ServerReceiveRemoveRemoteVoice(Word self, Word a1, Word a2) { return call<s32>(0x772D80, self, {a1, a2}); }
inline s32 Session_ReceiveAddPlayer(Word self, Word a1, Word a2) { return call<s32>(0x773120, self, {a1, a2}); }
inline s32 Session_ReceiveRemovePlayer(Word self, Word a1, Word a2) { return call<s32>(0x773420, self, {a1, a2}); }
inline s32 Session_ReceiveSessionManager(Word self, Word a1, Word a2) { return callVia<s32>(k3_007746F0, 0x7746F0, self, {a1, a2}); }
inline s32 Session_ReceiveHint(Word self, Word a1) { return callVia<s32>(k3_00777820, 0x777820, self, {a1}); }
inline s32 Session_DispatchQueuedMessage(Word edx_, Word a1) { return callRegisters<s32>(0x780670, 0, edx_, {a1}); }
inline s32 GamePeer_FlushMatchingRecords(Word self) { return call<s32>(0x7849C0, self); }
inline s32 PlayerRecord_SetSceneCheckResult(Word self, Word a1) { return callVia<s32>(k3_007F7460, 0x7F7460, self, {a1}); }
inline s32 PlayerRecord_SetCameraState(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007F7C60, 0x7F7C60, self, {a1, a2, a3, a4, a5}); }
inline s32 Session_ReceiveMessageE3(Word self) { return callVia<s32>(k3_007F8210, 0x7F8210, self); }
inline s32 Stationary_ApplyStateMessage(Word self) { return callVia<s32>(k3_0084EC10, 0x84EC10, self); }
inline s32 ObjectiveSync_DispatchReceived(Word self) { return callVia<s32>(k3_008E2390, 0x8E2390, self); }
inline s32 MapPing_HandleReceived(Word self) { return callVia<s32>(k3_008E2DA0, 0x8E2DA0, self); }
inline s32 PowerUpManager_OnPowerupBindingMessage(Word self, Word a1) { return callVia<s32>(k3_008E6D30, 0x8E6D30, self, {a1}); }
inline s32 PowerUpManager_OnPowerupEffectMessage(Word self, Word a1) { return callVia<s32>(k3_008EA4E0, 0x8EA4E0, self, {a1}); }
inline s32 PowerUpManager_OnPowerupMessage(Word self, Word a1) { return callVia<s32>(k3_008EE020, 0x8EE020, self, {a1}); }
inline s32 ObjectiveListsMessage_Apply(Word self) { return call<s32>(0x9105F0, self); }
inline s32 ScoreSyncMessage_Apply(Word self, Word ebx_) { return callWith<s32>(0x91C650, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 spawn_manager_handle_message(Word self, Word a1, Word a2) { return call<s32>(0x94B600, self, {a1, a2}); }
inline s32 Session_HandleHitFeedbackMessage(Word self, Word a1, Word a2) { return call<s32>(0x96F090, self, {a1, a2}); }
inline s32 WarningManager_ReportCommandBuilding(Word self, Word a1, Word a2) { return call<s32>(0x978A70, self, {a1, a2}); }
inline s32 Session_HandleWarningStringMessage(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x97B960, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
