// xai9a3c60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a3c60e_types.h"

namespace game::xai9a3c60e {
constexpr u32 kTable_BotApproachDepthCharge = game::exe::var::rdata::rdata_D1F71C;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge_ = game::exe::var::rdata::rdata_D1F718;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge__ = game::exe::var::rdata::rdata_D1F6FC;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge___ = game::exe::var::rdata::rdata_D1F6A0;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge____ = game::exe::var::rdata::rdata_D1F6D8;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge_____ = game::exe::var::rdata::rdata_D1F668;   // table of functions
constexpr u32 kTable_BotApproachDepthCharge______ = game::exe::var::rdata::rdata_D1F684;   // table of functions
constexpr u32 kText_state_moveTo = game::exe::var::text::state_moveTo;   // "_state_moveTo"
inline u32& g_F876B0 = global<u32>(game::exe::var::stepNumber);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline s32 BotTaskDepthCharge_RegisterStateNames(Word self) { return callVia<s32>(k3_009A3090, game::exe::fn::ai::BSP_BotTaskDepthCharge_RegisterStateNames, self); }
inline s32 BotApproachDepthCharge_PickAimOffset(Word self) { return callVia<s32>(k3_009A31A0, game::exe::fn::other::BSP_BotApproachDepthCharge_PickAimOffset, self); }
inline s32 BotApproachDepthCharge_UpdateStickHalfLength(Word self) { return callVia<s32>(k3_009A3290, game::exe::fn::other::BSP_BotApproachDepthCharge_UpdateStickHalfLength, self); }
inline s32 BotApproachDepthCharge_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A3390, game::exe::fn::other::BSP_BotApproachDepthCharge_Construct, self, {a1, a2}); }
inline s32 BotApproachDepthCharge_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A35D0, game::exe::fn::files::BSP_BotApproachDepthCharge_ConstructFromStream, self, {a1, a2}); }
inline s32 BotStateDepthChargeAttackRun_Construct(Word self, Word a1) { return callVia<s32>(k3_009A36A0, game::exe::fn::ai::BSP_BotStateDepthChargeAttackRun_Construct, self, {a1}); }
inline float BotStateDepthChargeGoAway_Heading(Word self) { return callFloatVia(k3_009A3CF0, game::exe::fn::other::BSP_BotStateDepthChargeGoAway_Heading, self); }
inline bool BotApproachDepthCharge_InReleaseWindow(Word self) { return callVia<bool>(k3_009A3FA0, game::exe::fn::other::BSP_BotApproachDepthCharge_InReleaseWindow, self); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, game::exe::fn::other::BSP_BotStateFollow_Exit, self); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, game::exe::fn::other::BSP_BotStateFollow_Enter_Provisional, self); }
inline s32 BotStateFollow_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2980, game::exe::fn::other::BSP_BotStateFollow_Construct, self, {a1, a2}); }
inline s32 BotStateMoveTo_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009C2AC0, game::exe::fn::other::BSP_BotStateMoveTo_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BotState_ConstructBase(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009C2B80, game::exe::fn::other::BSP_BotState_ConstructBase, self, {a1, a2, a3, a4}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, self, {a1, a2, a3, a4}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloatVia(k3_009FD570, game::exe::fn::ai::BSP_Bot_FlyToPointHeading, self, {a1, a2, a3, a4, a5, a6}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveReaderRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD4FE0, game::exe::fn::files::BSP_ArchiveReaderRef_Open, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_20* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Object_20*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Object_17* GameTuning_GetSingleton(Word self) { return callVia<Object_17*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, game::exe::fn::planes::numberPlanes, self, {Word(a)...}); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
}
}
