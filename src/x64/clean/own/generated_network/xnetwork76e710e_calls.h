// xnetwork76e710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76e710e_types.h"

namespace game::xnetwork76e710e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03034;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D03214;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(game::exe::var::view);
inline s32& g_F1AF2C = global<s32>(game::exe::var::data::data_F1AF2C);
inline Ref<Object_22>& g_F87198 = global<Ref<Object_22>>(game::exe::var::data::data_F87198);
inline Ref<Object_11>& g_F8A2FC = global<Ref<Object_11>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedUsername, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline s32 GameTuning_GetSingleton(Word self) { return callVia<s32>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 Game_ReassignUnitsOnPlayerDrop(Word self) { return callVia<s32>(k3_004D56E0, game::exe::fn::other::BSP_Game_ReassignUnitsOnPlayerDrop, self); }
inline bool Game_BuildSceneRecord(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(game::exe::fn::other::BSP_Game_BuildSceneRecord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 HudNarrativeScreen_ArmBlackoutFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9BA0, game::exe::fn::hudNarrativeScreen::armBlackoutFade, self, {a1, a2, a3}); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, game::exe::fn::movCam::ensureTarget, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage2E_ResolveEntity(Word self) { return callVia<s32>(k3_0076BE10, game::exe::fn::network::BSP_SessionMessage2E_ResolveEntity, self); }
inline s32 Replication_FlushQueuedRows() { return callVia<s32>(k3_0077C540, game::exe::fn::other::BSP_Replication_FlushQueuedRows, 0); }
inline s32 Replication_StepLocalPlayerRecord() { return callVia<s32>(k3_0077D7F0, game::exe::fn::other::BSP_Replication_StepLocalPlayerRecord, 0); }
inline s32 Replication_DrainChildQueues() { return callVia<s32>(k3_0077F5E0, game::exe::fn::other::BSP_Replication_DrainChildQueues, 0); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, game::exe::fn::network::BSP_SessionTransport_BroadcastExcept, self, {a1, a2}); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, game::exe::fn::network::BSP_SessionTransport_KickPeer, self, {a1, a2}); }
inline s32 MovCam_SetRefPosPolar(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_007A6E60, game::exe::fn::other::BSP_MovCam_SetRefPosPolar, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 Plane_SendSyncAckBatch() { return callVia<s32>(k3_007CCA50, game::exe::fn::planes::BSP_Plane_SendSyncAckBatch, 0); }
inline s32 function_7F7450(Word self) { return callVia<s32>(k3_007F7450, game::exe::fn::network::fn_7F7450, self); }
inline bool PlayerRecord_IsSceneCheckSet(Word self) { return callVia<bool>(k3_007F7470, game::exe::fn::other::BSP_PlayerRecord_IsSceneCheckSet, self); }
inline bool PlayerRecord_IsSceneCheckClear(Word self) { return callVia<bool>(k3_007F7480, game::exe::fn::other::BSP_PlayerRecord_IsSceneCheckClear, self); }
}
}
