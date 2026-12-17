// xai9ca310e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ca310e_types.h"

namespace game::xai9ca310e {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05870;   // table of functions
constexpr u32 kTable_BotStateStrafeAttackRun = game::exe::var::rdata::rdata_D21004;   // table of functions
constexpr u32 kTable_BotStateStrafeGoAway = game::exe::var::rdata::rdata_D2103C;   // table of functions
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return callVia<s32>(k3_00999F50, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, self, {a1}); }
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 BotTask_MakeTightTurn(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009BC030, game::exe::fn::ai::BSP_BotTask_MakeTightTurn, self, edx_, {a1}); }
inline s32 BotTask_MakeFlikFlak(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BC0A0, game::exe::fn::weapons::BSP_BotTask_MakeFlikFlak, self, edx_); }
inline s32 BotApproachStrafe_SeedGlide(Word self) { return callVia<s32>(k3_009CA3B0, game::exe::fn::other::BSP_BotApproachStrafe_SeedGlide, self); }
inline s32 BotApproachStrafe_RearmTargetPoint(Word self) { return callVia<s32>(k3_009CA780, game::exe::fn::ai::BSP_BotApproachStrafe_RearmTargetPoint, self); }
inline s32 BotStateStrafeGoAway_ReplanPitch(Word self) { return callVia<s32>(k3_009CB650, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanPitch, self); }
inline s32 BotStateStrafeGoAway_ReplanBank(Word self) { return callVia<s32>(k3_009CB780, game::exe::fn::other::BSP_BotStateStrafeGoAway_ReplanBank, self); }
inline BotTask* PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<BotTask*>(k3_009F9E40, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, self, {a1}); }
inline s32 BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<s32>(k3_009FA260, game::exe::fn::ai::BSP_BotApproachTargetRef_PickBodyFrameAimOffset, self); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline float PilotBot_PitchForAltitude(Word self, Word a1) { return callFloatVia(k3_009FB700, game::exe::fn::planes::BSP_PilotBot_PitchForAltitude, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Object_16* GameTuning_GetSingleton(Word self) { return callVia<Object_16*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 BotCondition_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_007B5C70, game::exe::fn::other::BSP_BotCondition_ConstructBase, self, {a1}); }
inline s32 BotCondition_PointDistance_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B5E20, game::exe::fn::other::BSP_BotCondition_PointDistance_Construct, self, {a1, a2, a3}); }
inline s32 PilotBot_OpportunisticRocketSetTarget(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B7870, game::exe::fn::weapons::BSP_PilotBot_OpportunisticRocketSetTarget, self, {a1, a2, a3, a4}); }
}
}
