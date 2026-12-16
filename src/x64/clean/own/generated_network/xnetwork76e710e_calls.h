// xnetwork76e710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork76e710e_types.h"

namespace game::xnetwork76e710e {
constexpr u32 kTable_Session = 0xD03034;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD03214;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_29>& g_E198C4 = global<Ref<Object_29>>(0xE198C4);
inline s32& g_F1AF2C = global<s32>(0xF1AF2C);
inline Ref<Object_22>& g_F87198 = global<Ref<Object_22>>(0xF87198);
inline Ref<Object_11>& g_F8A2FC = global<Ref<Object_11>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSelectedUsername(Word self) { return callVia<s32>(k3_00A3EAE0, 0xA3EAE0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return call<s32>(0xBF9280, 0, {a1, a2, a3}); }
inline s32 GameTuning_GetSingleton(Word self) { return call<s32>(0x42E740, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 Game_ReassignUnitsOnPlayerDrop(Word self) { return call<s32>(0x4D56E0, self); }
inline bool Game_BuildSceneRecord(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<bool>(0x4E1D70, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline s32 HudNarrativeScreen_ArmBlackoutFade(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5B9BA0, self, {a1, a2, a3}); }
inline MovCam* MovCam_EnsureTarget(Word self) { return callVia<MovCam*>(k3_005CD160, 0x5CD160, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage2E_ResolveEntity(Word self) { return call<s32>(0x76BE10, self); }
inline s32 Replication_FlushQueuedRows() { return call<s32>(0x77C540, 0); }
inline s32 Replication_StepLocalPlayerRecord() { return callVia<s32>(k3_0077D7F0, 0x77D7F0, 0); }
inline s32 Replication_DrainChildQueues() { return callVia<s32>(k3_0077F5E0, 0x77F5E0, 0); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 SessionTransport_KickPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784B10, 0x784B10, self, {a1, a2}); }
inline s32 MovCam_SetRefPosPolar(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0x7A6E60, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 Plane_SendSyncAckBatch() { return callVia<s32>(k3_007CCA50, 0x7CCA50, 0); }
inline s32 function_7F7450(Word self) { return callVia<s32>(k3_007F7450, 0x7F7450, self); }
inline bool PlayerRecord_IsSceneCheckSet(Word self) { return callVia<bool>(k3_007F7470, 0x7F7470, self); }
inline bool PlayerRecord_IsSceneCheckClear(Word self) { return callVia<bool>(k3_007F7480, 0x7F7480, self); }
}
}
