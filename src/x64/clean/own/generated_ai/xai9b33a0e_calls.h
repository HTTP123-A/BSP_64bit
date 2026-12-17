// xai9b33a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b33a0e_types.h"

namespace game::xai9b33a0e {
constexpr u32 kText_airBaseEntity = game::exe::var::text::airBaseEntity;   // "airBaseEntity"
constexpr u32 kText_approachAngle = game::exe::var::text::approachAngle;   // "approachAngle"
constexpr u32 kText_approachPitch = game::exe::var::text::approachPitch;   // "approachPitch"
constexpr u32 kText_standbyheightadd = game::exe::var::text::standbyheightadd;   // "standbyheightadd"
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
constexpr u32 kText_updateLandQueueTimer = game::exe::var::text::updateLandQueueTimer;   // "updateLandQueueTimer"
namespace exe {
inline s32 BotTask_SetOwner25C(Word self, Word a1) { return callVia<s32>(k3_0099B650, game::exe::fn::ai::BSP_BotTask_SetOwner25C, self, {a1}); }
inline s32 function_99B6E0() { return callVia<s32>(k3_0099B6E0, game::exe::fn::AI::fn_99B6E0, 0); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline BotStateFollow* BotTaskLand_PickCruiseState(Word self) { return callVia<BotStateFollow*>(k3_009AFA50, game::exe::fn::ai::BSP_BotTaskLand_PickCruiseState, self); }
inline s32 BotApproachLand_Geometry(Word self, Word a1) { return callVia<s32>(k3_009AFAF0, game::exe::fn::other::BSP_BotApproachLand_Geometry, self, {a1}); }
inline Object_5* BotApproachLand_ValidateSite(Word self) { return callVia<Object_5*>(k3_009B34D0, game::exe::fn::other::BSP_BotApproachLand_ValidateSite, self); }
inline s32 BotTaskLand_SwitchState(Word self, Word a1) { return callVia<s32>(k3_009B3680, game::exe::fn::ai::BSP_BotTaskLand_SwitchState, self, {a1}); }
inline s32 BotApproachLand_Save(Word self, Word a1) { return callVia<s32>(k3_009B37F0, game::exe::fn::other::BSP_BotApproachLand_Save, self, {a1}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, game::exe::fn::other::BSP_BotApproach_SaveAltitudeLeg, self, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 TimeFreqPair_Write(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00410E00, game::exe::fn::other::BSP_TimeFreqPair_Write, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline Object_5* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_5*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_19* GameTuning_GetSingleton(Word self) { return callVia<Object_19*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline Object_5* CommandTarget_ResolveObject(Word self) { return callVia<Object_5*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 AirOpsHolder_DebugDrawRunwayDistances(Word self) { return callVia<s32>(k3_006C2400, game::exe::fn::render::BSP_AirOpsHolder_DebugDrawRunwayDistances, self); }
inline bool AirOps_SquadronNotExcluded(Word self, Word a1) { return callVia<bool>(k3_006C4790, game::exe::fn::planes::notRefused, self, {a1}); }
inline s32 AirOps_RequestLanding(Word self, Word a1, Word a2) { return callVia<s32>(k3_006C54C0, game::exe::fn::planes::BSP_AirOps_RequestLanding, self, {a1, a2}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, game::exe::fn::weapons::BSP_WeaponDirector_RaiseCommandStage, self, {a1}); }
inline Object_5* WeaponDirector_IssueCommand(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_0071ECF0, game::exe::fn::planes::issueOrder, self, {a1, a2}); }
inline s32 DebugDraw_CircleWithHeading(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008608B0, game::exe::fn::render::BSP_DebugDraw_CircleWithHeading, self, {a1, a2, a3, a4}); }
}
}
