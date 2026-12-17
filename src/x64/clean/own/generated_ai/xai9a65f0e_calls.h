// xai9a65f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a65f0e_types.h"

namespace game::xai9a65f0e {
constexpr u32 kTable_AirOps = game::exe::vtable::SquadronWatcher;   // table of functions
constexpr u32 kTable_BotApproachDogfight = game::exe::var::rdata::rdata_D1F844;   // table of functions
constexpr u32 kTable_BotStateDogfightAttackRun = game::exe::var::rdata::rdata_D1F8B0;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge = game::exe::var::rdata::rdata_D1F738;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge_ = game::exe::var::rdata::rdata_D1F734;   // table of functions
constexpr u32 kTable_BotTaskDepthCharge__ = game::exe::var::rdata::rdata_D1F730;   // table of functions
constexpr u32 kTable_MotherShipSite = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kText_dogfight_aim = game::exe::var::text::dogfight_aim;   // "dogfight/aim"
constexpr u32 kText_dogfight_attackrun = game::exe::var::text::dogfight_attackrun;   // "dogfight/attackrun"
constexpr u32 kText_dogfight_avoid_roll = game::exe::var::text::dogfight_avoid_roll;   // "dogfight/avoid_roll"
constexpr u32 kText_dogfight_avoid_turn = game::exe::var::text::dogfight_avoid_turn;   // "dogfight/avoid_turn"
constexpr u32 kText_dogfight_maneuver = game::exe::var::text::dogfight_maneuver;   // "dogfight/maneuver"
constexpr u32 kText_dogfight_prepare = game::exe::var::text::dogfight_prepare;   // "dogfight/prepare"
constexpr u32 kText_follow_dogfight = game::exe::var::text::follow_dogfight;   // "follow (dogfight)"
constexpr u32 kText_moveto_dogfight = game::exe::var::text::moveto_dogfight;   // "moveto (dogfight)"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline s32& g_F87574 = global<s32>(game::exe::var::nowhere);
inline s32& g_F87578 = global<s32>(game::exe::var::data::data_F87578);
inline s32& g_F8757C = global<s32>(game::exe::var::data::data_F8757C);
namespace exe {
inline bool BotTask_BreakOffAllowedForUnit(Word self) { return callVia<bool>(k3_0099C230, game::exe::fn::ai::BSP_BotTask_BreakOffAllowedForUnit, self); }
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotTaskDepthCharge_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A5000, game::exe::fn::ai::BSP_BotTaskDepthCharge_ConstructApproachBlockFro, self, {a1, a2}); }
inline s32 BotTaskDepthCharge_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A5240, game::exe::fn::ai::BSP_BotTaskDepthCharge_Construct, self, {a1, a2}); }
inline bool BotTaskDepthCharge_IsAttackState(Word self, Word a1) { return callVia<bool>(k3_009A5420, game::exe::fn::ai::BSP_BotTaskDepthCharge_IsAttackState, self, {a1}); }
inline s32 BotTaskDepthCharge_UpdateState(Word self, Word a1) { return callVia<s32>(k3_009A5870, game::exe::fn::ai::BSP_BotTaskDepthCharge_UpdateState, self, {a1}); }
inline s32 BotApproachDepthCharge_Update(Word self, Word a1) { return callVia<s32>(k3_009A5F50, game::exe::fn::other::BSP_BotApproachDepthCharge_Update, self, {a1}); }
inline BotTaskDepthCharge* BotTaskDepthCharge_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskDepthCharge*>(k3_009A6820, game::exe::fn::ai::BSP_BotTaskDepthCharge_ConstructFromStream, self, {a1, a2}); }
inline s32 BotStateMoveTo_SetRanges(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BDE80, game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 BotApproachTargetRef_ResetAimOffset(Word self) { return callVia<s32>(k3_009FA350, game::exe::fn::ai::BSP_BotApproachTargetRef_ResetAimOffset, self); }
inline s32 BotApproachTargetRef_Construct(Word self, Word a1) { return callVia<s32>(k3_009FB200, game::exe::fn::ai::BSP_BotApproachTargetRef_Construct, self, {a1}); }
inline s32 BotApproachTargetRef_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009FB5E0, game::exe::fn::ai::BSP_BotApproachTargetRef_SetTarget, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_9* GameTuning_GetSingleton(Word self) { return callVia<Object_9*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 ObserverMember_Cleanup(Word self) { return callVia<s32>(k3_00653390, game::exe::fn::other::BSP_ObserverMember_Cleanup, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 PilotBot_OpportunisticRocketSetTarget(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B7870, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketSetTarget, self, {a1, a2, a3, a4}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
inline EntityPose* Unit_RequestOrdnanceRelease(Word self) { return callVia<EntityPose*>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 ObserverMember_Initialize(Word self, Word a1) { return callVia<s32>(k3_007F0F80, game::exe::fn::app::BSP_ObserverMember_Initialize, self, {a1}); }
}
}
