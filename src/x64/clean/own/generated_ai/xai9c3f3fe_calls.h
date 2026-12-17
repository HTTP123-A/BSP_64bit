// xai9c3f3fe_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c3f3fe_types.h"

namespace game::xai9c3f3fe {
constexpr u32 kTable_BotStateDiveBombAttackRun = game::exe::var::rdata::rdata_D20C68;   // table of functions
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline u32& g_F876B0 = global<u32>(game::exe::var::stepNumber);
namespace exe {
inline float PilotCommand_GetPitchTargetOrLive(Word self) { return callFloatVia(k3_0099B630, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, self); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, game::exe::fn::other::BSP_BotStateFollow_Enter_Provisional, self); }
inline s32 BotTaskDiveBombApproach_RedrawAimError(Word self) { return callVia<s32>(k3_009C3DA0, game::exe::fn::render::BSP_BotTaskDiveBombApproach_RedrawAimError, self); }
inline s32 BotStateDiveBombGoAway_UpdateTurnHeading(Word self) { return callVia<s32>(k3_009C47D0, game::exe::fn::weapons::BSP_BotStateDiveBombGoAway_UpdateTurnHeading, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 PilotBot_CommandCruiseAltitude(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_009FBA50, game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, self, {a1, a2, a3, a4}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return callVia<Object_8*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline float Unit_LargestAaGunRange(Word self) { return callFloatVia(k3_007B5BE0, game::exe::fn::weapons::BSP_Unit_LargestAaGunRange, self); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return callVia<s32>(k3_007C1DB0, game::exe::fn::other::BSP_Unit_CountRemainingOrdnanceRounds, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, game::exe::fn::planes::levelSpeed, self); }
inline s32 Bot_NearFieldUnitAvoidanceProbe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_007F0280, game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, self, {a1, a2, a3, a4, a5, a6}); }
}
}
