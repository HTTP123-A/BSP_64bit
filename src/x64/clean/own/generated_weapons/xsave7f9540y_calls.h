// xsave7f9540y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave7f9540y_types.h"

namespace game::xsave7f9540y {
constexpr u32 kText_Achievements = 0xCF8560;   // "Achievements"
constexpr u32 kText_AllSeenHints = 0xD08C50;   // "AllSeenHints"
constexpr u32 kText_AlliedNoseArt = 0xD08CA8;   // "AlliedNoseArt"
constexpr u32 kText_Bonus = 0xD08C74;   // "Bonus"
constexpr u32 kText_Difficulty = 0xD08CDC;   // "Difficulty"
constexpr u32 kText_DropRateDC = 0xD08C90;   // "DropRateDC"
constexpr u32 kText_DropRateTC = 0xD08C9C;   // "DropRateTC"
constexpr u32 kText_JapanNoseArt = 0xD08CB8;   // "JapanNoseArt"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_PlayerProfile = 0xD08CF0;   // "PlayerProfile"
constexpr u32 kText_RANK = 0xCEF15C;   // "RANK"
constexpr u32 kText_SavedLobbyFilters = 0xD08C3C;   // "SavedLobbyFilters"
constexpr u32 kText_Score = 0xCF854C;   // "Score"
constexpr u32 kText_SeenUnlocks = 0xD08C60;   // "SeenUnlocks"
constexpr u32 kText_SelectedDifficulty = 0xD08CC8;   // "SelectedDifficulty"
constexpr u32 kText_SelectedMissionID = 0xD08C7C;   // "SelectedMissionID"
constexpr u32 kText_Unlocks = 0xD08C6C;   // "Unlocks"
constexpr u32 kText_Version = 0xD013BC;   // "Version"
constexpr u32 kText_Voice = 0xD08CE8;   // "Voice"
constexpr u32 kText_arraySize = 0xD08BFC;   // "arraySize"
constexpr u32 kText_filterFreeSlots = 0xD08C18;   // "filterFreeSlots"
constexpr u32 kText_filterLatency = 0xD08C08;   // "filterLatency"
constexpr u32 kText_filterPlayerCount = 0xD08C28;   // "filterPlayerCount"
constexpr u32 kText_finished = 0xD09FD8;   // "finished"
inline Object_18& g_E08F80 = global<Object_18>(0xE08F80);
inline Ref<MissionEvents>& g_F8A0C4 = global<Ref<MissionEvents>>(0xF8A0C4);
namespace exe {
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, 0x43F080, self); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline s32 RawStringTree_Increment(Word self) { return call<s32>(0x4BE730, self); }
inline s32 CommandTarget_InitializeRawStorage(Word self) { return callVia<s32>(k3_004F1830, 0x4F1830, self); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return call<s32>(0x4FBD20, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline bool Entity_IsHostileToParty(Word self, Word a1) { return callVia<bool>(k3_005457C0, 0x5457C0, self, {a1}); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, 0x71BE60, self); }
inline EntityCommand* WeaponDirector_CommandPathCursor(Word self, Word a1) { return call<EntityCommand*>(0x71BFF0, self, {a1}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, 0x71D810, self, {a1}); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, 0x71D9E0, self, {a1}); }
inline s32 WeaponDirector_IssueCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071ECF0, 0x71ECF0, self, {a1, a2}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
template <class... A> s32 Unit_FormationLeader(Word self, A... a) { return call<s32>(0x7788D0, self, {Word(a)...}); }
inline bool EntityCommand_PathCursorFollowStep(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0x7ADD70, self, {a1, a2, a3, a4, a5, a6}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, 0x82E850, self); }
inline s32 WeaponDirector_ReleaseInvalidFireTarget(Word self) { return call<s32>(0x835F60, self); }
inline s32 MissionProgress_WriteArchive(Word self, Word a1) { return call<s32>(0x90CB40, self, {a1}); }
inline s32 MissionEvents_ReportCommand(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00984300, 0x984300, self, {a1, a2, a3, a4}); }
}
}
