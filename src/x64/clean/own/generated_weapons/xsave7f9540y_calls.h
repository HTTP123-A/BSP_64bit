// xsave7f9540y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave7f9540y_types.h"

namespace game::xsave7f9540y {
constexpr u32 kText_Achievements = game::exe::var::text::Achievements;   // "Achievements"
constexpr u32 kText_AllSeenHints = game::exe::var::text::AllSeenHints;   // "AllSeenHints"
constexpr u32 kText_AlliedNoseArt = game::exe::var::text::AlliedNoseArt;   // "AlliedNoseArt"
constexpr u32 kText_Bonus = game::exe::var::text::Bonus;   // "Bonus"
constexpr u32 kText_Difficulty = game::exe::var::text::Difficulty;   // "Difficulty"
constexpr u32 kText_DropRateDC = game::exe::var::text::DropRateDC;   // "DropRateDC"
constexpr u32 kText_DropRateTC = game::exe::var::text::DropRateTC;   // "DropRateTC"
constexpr u32 kText_JapanNoseArt = game::exe::var::text::JapanNoseArt;   // "JapanNoseArt"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_PlayerProfile = game::exe::var::text::PlayerProfile;   // "PlayerProfile"
constexpr u32 kText_RANK = game::exe::var::text::RANK;   // "RANK"
constexpr u32 kText_SavedLobbyFilters = game::exe::var::text::SavedLobbyFilters;   // "SavedLobbyFilters"
constexpr u32 kText_Score = game::exe::var::text::Score;   // "Score"
constexpr u32 kText_SeenUnlocks = game::exe::var::text::SeenUnlocks;   // "SeenUnlocks"
constexpr u32 kText_SelectedDifficulty = game::exe::var::text::SelectedDifficulty;   // "SelectedDifficulty"
constexpr u32 kText_SelectedMissionID = game::exe::var::text::SelectedMissionID;   // "SelectedMissionID"
constexpr u32 kText_Unlocks = game::exe::var::text::Unlocks;   // "Unlocks"
constexpr u32 kText_Version = game::exe::var::text::Version;   // "Version"
constexpr u32 kText_Voice = game::exe::var::text::Voice;   // "Voice"
constexpr u32 kText_arraySize = game::exe::var::text::arraySize;   // "arraySize"
constexpr u32 kText_filterFreeSlots = game::exe::var::text::filterFreeSlots;   // "filterFreeSlots"
constexpr u32 kText_filterLatency = game::exe::var::text::filterLatency;   // "filterLatency"
constexpr u32 kText_filterPlayerCount = game::exe::var::text::filterPlayerCount;   // "filterPlayerCount"
constexpr u32 kText_finished = game::exe::var::text::finished;   // "finished"
inline Object_18& g_E08F80 = global<Object_18>(game::exe::var::ai::followPath);
inline Ref<MissionEvents>& g_F8A0C4 = global<Ref<MissionEvents>>(game::exe::var::missionEvents);
namespace exe {
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, game::exe::fn::entity::isAliveAndVisible, self); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 RawStringTree_Increment(Word self) { return callVia<s32>(k3_004BE730, game::exe::fn::other::BSP_RawStringTree_Increment_004be730, self); }
inline s32 CommandTarget_InitializeRawStorage(Word self) { return callVia<s32>(k3_004F1830, game::exe::fn::ai::BSP_CommandTarget_InitializeRawStorage, self); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline bool Entity_IsHostileToParty(Word self, Word a1) { return callVia<bool>(k3_005457C0, game::exe::fn::entity::isHostileTo, self, {a1}); }
inline s32 WeaponDirector_FilledSlotCount(Word self) { return callVia<s32>(k3_0071BE60, game::exe::fn::planes::countOrders, self); }
inline EntityCommand* WeaponDirector_CommandPathCursor(Word self, Word a1) { return callVia<EntityCommand*>(k3_0071BFF0, game::exe::fn::planes::pathOfOrder, self, {a1}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, game::exe::fn::weapons::BSP_WeaponDirector_RaiseCommandStage, self, {a1}); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, game::exe::fn::planes::raiseStage, self, {a1}); }
inline s32 WeaponDirector_IssueCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071ECF0, game::exe::fn::planes::issueOrder, self, {a1, a2}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
template <class... A> s32 Unit_FormationLeader(Word self, A... a) { return callVia<s32>(k3_007788D0, game::exe::fn::entity::leaderOf, self, {Word(a)...}); }
inline bool EntityCommand_PathCursorFollowStep(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_007ADD70, game::exe::fn::path::follow, self, {a1, a2, a3, a4, a5, a6}); }
inline float ShipClass_GetTurnRadius(Word self) { return callFloatVia(k3_0082E850, game::exe::fn::ship::turnRadius, self); }
inline s32 WeaponDirector_ReleaseInvalidFireTarget(Word self) { return callVia<s32>(k3_00835F60, game::exe::fn::weapons::BSP_WeaponDirector_ReleaseInvalidFireTarget, self); }
inline s32 MissionProgress_WriteArchive(Word self, Word a1) { return callVia<s32>(k3_0090CB40, game::exe::fn::script::BSP_MissionProgress_WriteArchive, self, {a1}); }
inline s32 MissionEvents_ReportCommand(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00984300, game::exe::fn::missionScript::reportOrder, self, {a1, a2, a3, a4}); }
}
}
