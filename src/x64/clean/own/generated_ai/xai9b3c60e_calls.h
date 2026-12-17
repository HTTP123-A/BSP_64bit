// xai9b3c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9b3c60e_types.h"

namespace game::xai9b3c60e {
constexpr u32 kTable_BotApproachLevelBomb = game::exe::var::rdata::rdata_D200A8;   // table of functions
constexpr u32 kTable_BotStateLevelBombAttackRun = game::exe::var::rdata::rdata_D20100;   // table of functions
constexpr u32 kTable_BotTaskLand = game::exe::var::rdata::rdata_D1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = game::exe::var::rdata::rdata_D1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = game::exe::var::rdata::rdata_D1FF90;   // table of functions
constexpr u32 kText_LevelBomb_aim = game::exe::var::text::LevelBomb_aim;   // "LevelBomb/aim"
constexpr u32 kText_LevelBomb_attackrun = game::exe::var::text::LevelBomb_attackrun;   // "LevelBomb/attackrun"
constexpr u32 kText_LevelBomb_goaway = game::exe::var::text::LevelBomb_goaway;   // "LevelBomb/goaway"
constexpr u32 kText_LevelBomb_prepare = game::exe::var::text::LevelBomb_prepare;   // "LevelBomb/prepare"
constexpr u32 kText_LevelBomb_release = game::exe::var::text::LevelBomb_release;   // "LevelBomb/release"
constexpr u32 kText_follow_LevelBomb = game::exe::var::text::follow_LevelBomb;   // "follow (LevelBomb)"
constexpr u32 kText_moveto_LevelBomb = game::exe::var::text::moveto_LevelBomb;   // "moveto (LevelBomb)"
constexpr u32 kText_spd_f = game::exe::var::text::spd_f;   // " spd:%f"
namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase() { return callVia<s32>(k3_0099B660, game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, 0); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline BotStateLandBegin* BotTaskLand_PickCruiseState(Word self) { return callVia<BotStateLandBegin*>(k3_009AFA50, game::exe::fn::ai::BSP_BotTaskLand_PickCruiseState, self); }
inline s32 BotTaskLand_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B3040, game::exe::fn::ai::BSP_BotTaskLand_ConstructApproachBlockFromStream, self, {a1, a2}); }
inline s32 BotTaskLand_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009B3240, game::exe::fn::ai::BSP_BotTaskLand_Construct, self, {a1, a2}); }
inline bool BotStateLandFinal_ParkRule(Word self) { return callVia<bool>(k3_009B3370, game::exe::fn::other::BSP_BotStateLandFinal_ParkRule, self); }
inline s32 BotTaskLand_SwitchState(Word self, Word a1) { return callVia<s32>(k3_009B3680, game::exe::fn::ai::BSP_BotTaskLand_SwitchState, self, {a1}); }
inline s32 BotTaskLand_StateRuleParkEdge(Word self) { return callVia<s32>(k3_009B3770, game::exe::fn::ai::BSP_BotTaskLand_StateRuleParkEdge, self); }
inline bool BotStateLandBegin_FinalRule(Word self) { return callVia<bool>(k3_009B3C00, game::exe::fn::other::BSP_BotStateLandBegin_FinalRule, self); }
inline BotTaskLand* BotTaskLand_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskLand*>(k3_009B4120, game::exe::fn::ai::BSP_BotTaskLand_ConstructFromStream, self, {a1, a2}); }
inline s32 BotApproachLevelBomb_RedrawAimError(Word self) { return callVia<s32>(k3_009B4400, game::exe::fn::render::BSP_BotApproachLevelBomb_RedrawAimError, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, game::exe::fn::ai::BSP_BotApproachTargetRef_SetAimError, self, {a1}); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return callVia<s32>(k3_009FB200, game::exe::fn::ai::BSP_BotApproachTargetRef_Construct, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_5* GameTuning_GetSingleton(Word self) { return callVia<Object_5*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
template <class... A> s32 FormatString256(A... a) { return callVia<s32>(k3_004B8490, game::exe::fn::other::BSP_FormatString256, 0, {Word(a)...}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B7CC0, game::exe::fn::other::STL_String_AppendPtrCount_007b7cc0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline float Unit_LongestRackStickTime(Word self) { return callFloatVia(k3_007C1FB0, game::exe::fn::other::BSP_Unit_LongestRackStickTime, self); }
}
}
