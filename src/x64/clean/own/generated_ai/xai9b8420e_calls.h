// xai9b8420e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b8420e_types.h"

namespace game::xai9b8420e {
constexpr u32 kTable_BotTaskLevelBomb = game::exe::var::rdata::rdata_D2020C;   // table of functions
constexpr u32 kTable_BotTaskLevelBomb_ = game::exe::var::rdata::rdata_D20208;   // table of functions
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return callVia<s32>(k3_0099B660, game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, 0); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, game::exe::fn::ai::BSP_BotTask_AbandonIfStale, self); }
inline bool BotTask_BreakOffAllowedForUnit(Word self) { return callVia<bool>(k3_0099C230, game::exe::fn::ai::BSP_BotTask_BreakOffAllowedForUnit, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotTaskLevelBomb_DestructApproachBlock(Word self) { return callVia<s32>(k3_009B6480, game::exe::fn::weapons::BSP_BotTaskLevelBomb_DestructApproachBlock, self); }
inline s32 BotTaskLevelBomb_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B77C0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_ConstructApproachBlockFromS, self, {a1, a2}); }
inline s32 BotTaskLevelBomb_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B7990, game::exe::fn::weapons::BSP_BotTaskLevelBomb_Construct, self, {a1, a2}); }
inline bool BotStateLevelBombPrepare_IsWaiting(Word self) { return callVia<bool>(k3_009B7A80, game::exe::fn::weapons::BSP_BotStateLevelBombPrepare_IsWaiting, self); }
inline bool BotStateLevelBombGoAway_IsClear(Word self) { return callVia<bool>(k3_009B7AB0, game::exe::fn::weapons::BSP_BotStateLevelBombGoAway_IsClear, self); }
inline bool BotStateLevelBombAim_ShouldRelease(Word self) { return callVia<bool>(k3_009B7B10, game::exe::fn::weapons::BSP_BotStateLevelBombAim_ShouldRelease, self); }
inline bool BotStateLevelBombAim_ShouldAbort(Word self) { return callVia<bool>(k3_009B7B40, game::exe::fn::weapons::BSP_BotStateLevelBombAim_ShouldAbort, self); }
inline bool BotTaskLevelBomb_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009B7B70, game::exe::fn::weapons::BSP_BotTaskLevelBomb_IsAttackState, self, {a1}); }
inline s32 BotApproachLevelBomb_Update(Word self, Word a1) { return callVia<s32>(k3_009B7C90, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Update, self, {a1}); }
inline s32 BotTaskLevelBomb_SetState(Word self, Word a1) { return callVia<s32>(k3_009B84A0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_SetState, self, {a1}); }
inline s32 BotApproachLevelBomb_Save(Word self, Word a1) { return callVia<s32>(k3_009B84E0, game::exe::fn::weapons::BSP_BotApproachLevelBomb_Save, self, {a1}); }
inline s32 BotTaskLevelBomb_EnterAttackState(Word self) { return callVia<s32>(k3_009B8820, game::exe::fn::weapons::BSP_BotTaskLevelBomb_EnterAttackState, self); }
inline s32 BotTaskLevelBomb_UpdateState(Word self, Word a1) { return callVia<s32>(k3_009B88F0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_UpdateState, self, {a1}); }
inline BotTaskLevelBomb* BotTaskLevelBomb_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskLevelBomb*>(k3_009B8EE0, game::exe::fn::weapons::BSP_BotTaskLevelBomb_ConstructFromStream, self, {a1, a2}); }
inline s32 BotStateMoveTo_SetRanges(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BDE80, game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, self, {a1, a2, a3}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, game::exe::fn::other::BSP_BotApproach_SaveAltitudeLeg, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_12* GameTuning_GetSingleton(Word self) { return callVia<Object_12*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline Unit* Unit_RequestOrdnanceRelease(Word self) { return callVia<Unit*>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
}
}
