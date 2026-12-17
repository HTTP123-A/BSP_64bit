// xnetwork76f630e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76f630e_types.h"

namespace game::xnetwork76f630e {
constexpr u32 kTable_SessionMessage06 = game::exe::var::rdata::rdata_D0305C;   // table of functions
constexpr u32 kTable_SessionMessage33 = game::exe::var::rdata::rdata_D036A8;   // table of functions
constexpr u32 kTable_SessionMessage34 = game::exe::var::rdata::rdata_D036BC;   // table of functions
constexpr u32 kText_MMultiPlayer_ServerRemovePlayer_slot_d_d = game::exe::var::rdata::rdata_D03A10;   // "MMultiPlayer::ServerRemovePlayer: slot: %d/%d, private: %d/%d, will: %d\n"
constexpr u32 kText_sent_MQuitMsg = game::exe::var::text::sent_MQuitMsg;   // "--- sent MQuitMsg"
inline float& g_E08178 = global<float>(game::exe::var::reloadSpeed);
inline s32& g_E0AF1C = global<s32>(game::exe::var::data::data_E0AF1C);
inline float& g_E0B6C8 = global<float>(game::exe::var::data::data_E0B6C8);
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_21>& g_E19698 = global<Ref<Object_21>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_17>& g_E198AC = global<Ref<Object_17>>(game::exe::var::menus::main);
inline Ref<Object_31>& g_E198B4 = global<Ref<Object_31>>(game::exe::var::menus::network);
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(game::exe::var::view);
inline s32& g_F1AF2C = global<s32>(game::exe::var::data::data_F1AF2C);
inline s32& g_F1AF30 = global<s32>(game::exe::var::data::data_F1AF30);
inline u8& g_F876A1 = global<u8>(game::exe::var::data::data_F876A1);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
inline Ref<Object_26>& g_F8A2FC = global<Ref<Object_26>>(game::exe::var::networkSession);
namespace exe {
inline s32 function_4254B0_6(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6}); }
inline s32 MNetworkClientXLive_Create(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A41C70, game::exe::fn::network::BSP_MNetworkClientXLive_Create, self, edx_, {a1, a2}); }
inline s32 MNetworkServerXLive_Create(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00A42170, game::exe::fn::network::BSP_MNetworkServerXLive_Create, self, edx_, {a1, a2, a3}); }
inline s32 XLiveSession_RemoveRemotePlayer(Word self, Word a1) { return callVia<s32>(k3_00A4B180, game::exe::fn::network::BSP_XLiveSession_RemoveRemotePlayer, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline float Math_AbsFloatByRef_Provisional(Word self) { return callFloatVia(k3_0042BE90, game::exe::fn::other::BSP_Math_AbsFloatByRef_Provisional, self); }
inline s32 SessionMessage19_Construct(Word self) { return callVia<s32>(k3_004B6050, game::exe::fn::network::BSP_SessionMessage19_Construct, self); }
inline bool Game_HasLocalPlayerSlot(Word self) { return callVia<bool>(k3_004B6BC0, game::exe::fn::other::BSP_Game_HasLocalPlayerSlot, self); }
inline s32 Game_ResetParticipantTable(Word self) { return callVia<s32>(k3_004BB160, game::exe::fn::other::BSP_Game_ResetParticipantTable, self); }
inline s32 Game_SetGameMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BC890, game::exe::fn::menu::setGameMode, self, {a1, a2}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_ClearSceneRecords(Word self) { return callVia<s32>(k3_004C8900, game::exe::fn::other::BSP_Game_ClearSceneRecords, self); }
inline s32 Game_SetCommandLineText(Word self, Word a1) { return callVia<s32>(k3_004C8950, game::exe::fn::hud::BSP_Game_SetCommandLineText, self, {a1}); }
inline s32 Game_NotifyPlayerLeft(Word self, Word a1) { return callVia<s32>(k3_004D0FC0, game::exe::fn::other::BSP_Game_NotifyPlayerLeft, self, {a1}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 Game_CheckMultiplayerPlayerCount(Word self) { return callVia<s32>(k3_004D87B0, game::exe::fn::mission::checkPlayers, self); }
inline bool Game_BuildSceneRecord(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(game::exe::fn::other::BSP_Game_BuildSceneRecord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, game::exe::fn::movCam::ensureTarget, self); }
inline s32 Session_PostSystemChatLine(Word self, Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::network::BSP_Session_PostSystemChatLine, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 MultiGameLobby_SelectMapByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_005D92B0, game::exe::fn::network::BSP_MultiGameLobby_SelectMapByName, self, {a1, a2}); }
inline s32 MultiGameLobby_OnSceneIndexReceived(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_MultiGameLobby_OnSceneIndexReceived, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 PleaseWaitScreen_RenderFrameNow() { return callVia<s32>(k3_0060D570, game::exe::fn::render::BSP_PleaseWaitScreen_RenderFrameNow, 0); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage34_Destroy(Word self) { return callVia<s32>(k3_00765D90, game::exe::fn::network::BSP_SessionMessage34_Destroy, self); }
inline SessionMessage* SessionMessage05_BuildServerInfo(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return callVia<SessionMessage*>(k3_0076B670, game::exe::fn::network::BSP_SessionMessage05_BuildServerInfo, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 SessionMessage2F_ResolveEntity(Word self) { return callVia<s32>(k3_0076BEA0, game::exe::fn::network::BSP_SessionMessage2F_ResolveEntity, self); }
inline s32 Session_TickTransportCountdowns(Word self, Word a1) { return callVia<s32>(k3_0076C4A0, game::exe::fn::network::BSP_Session_TickTransportCountdowns, self, {a1}); }
inline s32 Session_HostSelectPlayer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076C840, game::exe::fn::network::BSP_Session_HostSelectPlayer, self, {a1, a2}); }
inline s32 SessionInfo_RecountSlots(Word self) { return callVia<s32>(k3_0076DBE0, game::exe::fn::network::BSP_SessionInfo_RecountSlots, self); }
inline s32 function_76E990() { return callVia<s32>(k3_0076E990, game::exe::fn::other::fn_76E990, 0); }
inline s32 Session_RefreshFromOnlineSession(Word self) { return callVia<s32>(k3_0076F0E0, game::exe::fn::network::BSP_Session_RefreshFromOnlineSession, self); }
inline s32 Session_StepEntityReplication(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076F210, game::exe::fn::network::BSP_Session_StepEntityReplication, self, {a1, a2}); }
inline s32 Session_ReassignPeerUnits(Word a1) { return callVia<s32>(k3_0076F2B0, game::exe::fn::network::BSP_Session_ReassignPeerUnits, 0, {a1}); }
inline Object_8* function_76F8A0(Word self) { return callVia<Object_8*>(k3_0076F8A0, game::exe::fn::network::fn_76F8A0, self); }
inline SessionMessage34* SessionMessage34_ConstructWithString(Word self, Word a1) { return callVia<SessionMessage34*>(k3_0076F9E0, game::exe::fn::network::BSP_SessionMessage34_ConstructWithString, self, {a1}); }
inline s32 Session_SetPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770750, game::exe::fn::render::BSP_Session_SetPlayerSurrender, self, {a1, a2}); }
inline s32 GamePeerPairs_Reset(Word self) { return callVia<s32>(k3_00778590, game::exe::fn::network::BSP_GamePeerPairs_Reset_00778590, self); }
inline s32 function_77E4C0(Word self) { return callVia<s32>(k3_0077E4C0, game::exe::fn::network::fn_77E4C0, self); }
inline s32 SessionTransport_StepCurrent(Word self) { return callVia<s32>(k3_00782870, game::exe::fn::network::BSP_SessionTransport_StepCurrent, self); }
inline s32 SessionTransport_SendLocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783DC0, game::exe::fn::network::BSP_SessionTransport_SendLocked, self, {a1, a2}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
inline bool MNetwork_ConsumeSinglePeerFlag1A(Word self) { return callVia<bool>(k3_00784CD0, game::exe::fn::network::BSP_MNetwork_ConsumeSinglePeerFlag1A, self); }
inline s32 GamePeerRows_EnableProbes(Word self) { return callVia<s32>(k3_00785F90, game::exe::fn::network::BSP_GamePeerRows_EnableProbes, self); }
inline s32 GamePeerRows_DisableProbes(Word self) { return callVia<s32>(k3_00785FC0, game::exe::fn::network::BSP_GamePeerRows_DisableProbes, self); }
inline float Session_AveragePeerQuality(Word self) { return callFloatVia(k3_00786030, game::exe::fn::network::BSP_Session_AveragePeerQuality, self); }
inline s32 GamePeerRows_Update(Word self, Word a1) { return callVia<s32>(k3_007866B0, game::exe::fn::network::BSP_GamePeerRows_Update, self, {a1}); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, game::exe::fn::network::BSP_GamePeerRows_Reset_007868C0, self, {a1}); }
inline s32 MovCam_SetRefPosRadius(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007A7070, game::exe::fn::movCam::setRefPosRadius, self, {a1, a2, a3, a4, a5, a6}); }
}
}
