// xscript839640_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript839640_types.h"

namespace game::xscript839640 {
constexpr u32 kText_finished = 0xD09FD8;   // "finished"
inline Entity& g_E08F68 = global<Entity>(0xE08F68);
inline Entity& g_E08F80 = global<Entity>(0xE08F80);
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<MissionEvents>& g_F8A0C4 = global<Ref<MissionEvents>>(0xF8A0C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline Object_28* GameTuning_GetSingleton(Word self) { return call<Object_28*>(0x42E740, self); }
inline s32* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32*>(k3_00465080, 0x465080, self, {a1, a2}); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, 0x521EA0, self); }
inline Vec3* OptionalVector3_GetOrDefault(Word self, Word a1) { return callVia<Vec3*>(k3_0059BD20, 0x59BD20, self, {a1}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return call<s32>(0x669CF0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline bool Entity_VKindIs1Or2(Word self) { return callVia<bool>(k3_006BC030, 0x6BC030, self); }
inline EntityPose* WeaponDirector_FilledSlotCount(Word self) { return callVia<EntityPose*>(k3_0071BE60, 0x71BE60, self); }
inline EntityCommand* WeaponDirector_CommandPathCursor(Word self, Word a1) { return call<EntityCommand*>(0x71BFF0, self, {a1}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, 0x71D810, self, {a1}); }
inline s32 WeaponDirector_SendClearCommands(Word self) { return callVia<s32>(k3_0071D880, 0x71D880, self); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, 0x71D9E0, self, {a1}); }
inline EntityPose* WeaponDirector_IssueCommand(Word self, Word a1, Word a2) { return callVia<EntityPose*>(k3_0071ECF0, 0x71ECF0, self, {a1, a2}); }
inline bool Gun_FireIfReady(Word self) { return call<bool>(0x727E30, self); }
inline bool EntityCommand_PathCursorFollowStep(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0x7ADD70, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, 0x7D03A0, self); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return callVia<s32>(k3_007F16D0, 0x7F16D0, self, {a1}); }
inline s32 SettingsRecord30_Assign(Word self, Word a1) { return callVia<s32>(k3_00839490, 0x839490, self, {a1}); }
inline s32 STL_CopyShipyardSlots(Word a1, Word a2, Word a3) { return call<s32>(0x8473F0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardShipyardSlots(Word a1, Word a2, Word a3) { return call<s32>(0x847480, 0, {a1, a2, a3}); }
inline u8 PartySlot_IsAiHeld(Word a1) { return call<u8>(0x927F10, 0, {a1}); }
inline s32 MissionEvents_ReportCommand(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00984300, 0x984300, self, {a1, a2, a3, a4}); }
}
}
