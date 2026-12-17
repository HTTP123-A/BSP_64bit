// xai9d0c10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d0c10e_types.h"

namespace game::xai9d0c10e {
constexpr u32 kTable_BotTaskTorpedo = game::exe::var::rdata::rdata_D213C8;   // table of functions
constexpr u32 kTable_BotTaskTorpedo_ = game::exe::var::rdata::rdata_D213C0;   // table of functions
constexpr u32 kTable_BotTaskTorpedo__ = game::exe::var::rdata::rdata_D213BC;   // table of functions
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline u32& g_F876B0 = global<u32>(game::exe::var::stepNumber);
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, game::exe::fn::other::BSP_BotStateFollow_Enter_Provisional, self); }
inline s32 BotStateFollow_Tick(Word self, Word a1) { return callVia<s32>(k3_009C1FD0, game::exe::fn::other::BSP_BotStateFollow_Tick, self, {a1}); }
inline s32 BotApproachTorpedo_RedrawAimError(Word self) { return callVia<s32>(k3_009D02A0, game::exe::fn::render::BSP_BotApproachTorpedo_RedrawAimError, self); }
inline s32 BotStateTorpedoGoAway_UpdateGeometry(Word self) { return callVia<s32>(k3_009D0C10, game::exe::fn::weapons::BSP_BotStateTorpedoGoAway_UpdateGeometry, self); }
inline PlaneSquadron* BotApproachTorpedo_UpdateRunTime(Word self) { return callVia<PlaneSquadron*>(k3_009D1360, game::exe::fn::weapons::BSP_BotApproachTorpedo_UpdateRunTime, self); }
inline float BotApproachTorpedo_TimeToTarget(Word self) { return callFloatVia(k3_009D1500, game::exe::fn::weapons::BSP_BotApproachTorpedo_TimeToTarget, self); }
inline s32 BotStateTorpedoPrepare_ReleaseGated(Word self, Word a1) { return callVia<s32>(k3_009D25A0, game::exe::fn::weapons::BSP_BotStateTorpedoPrepare_ReleaseGated, self, {a1}); }
inline s32 BotTaskTorpedo_ConstructStates(Word self, Word a1, Word a2) { return callVia<s32>(k3_009D2DA0, game::exe::fn::weapons::BSP_BotTaskTorpedo_ConstructStates, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, self, {a1}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_009FD570, game::exe::fn::ai::BSP_Bot_FlyToPointHeading, self, {a1, a2, a3, a4, a5, a6}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Geometry_HeadingAngle(Word self) { return callFloatVia(k3_00414EB0, game::exe::fn::other::BSP_Geometry_HeadingAngle, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return callVia<Object_12*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline float Unit_LargestAaGunRange(Word self) { return callFloatVia(k3_007B5BE0, game::exe::fn::weapons::BSP_Unit_LargestAaGunRange, self); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, game::exe::fn::weapon::dropFallTime, self, {a1}); }
inline float WeaponController_TorpedoRunValue(Word self) { return callFloatVia(k3_007BCFA0, game::exe::fn::weapons::BSP_WeaponController_TorpedoRunValue, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, game::exe::fn::planes::numberPlanes, self, {Word(a)...}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
}
}
