// xai9a76e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a76e0e_types.h"

namespace game::xai9a76e0e {
constexpr u32 kTable_BotStateDogfightManeuver = game::exe::var::rdata::rdata_D1F960;   // table of functions
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
namespace exe {
inline s32 BotTaskDogfight_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009A7650, game::exe::fn::ai::BSP_BotTaskDogfight_SetTarget, self, {a1}); }
inline bool BotStateDogfightManeuver_IsThreatened(Word self, Word a1) { return callVia<bool>(k3_009A85B0, game::exe::fn::other::BSP_BotStateDogfightManeuver_IsThreatened, self, {a1}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, self, {a1}); }
inline s32 PilotBot_CommandPitchToPoint_Provisional(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9ED0, game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline BotTaskDogfight* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<BotTaskDogfight*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline BotTaskDogfight* GameTuning_GetSingleton(Word self) { return callVia<BotTaskDogfight*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline s32 PilotPlan_SetDirectThrottle(Word self, Word a1) { return callVia<s32>(k3_007B4ED0, game::exe::fn::planes::BSP_PilotPlan_SetDirectThrottle, self, {a1}); }
inline s32 LandMoveToState_Destroy(Word self) { return callVia<s32>(k3_007B65E0, game::exe::fn::other::BSP_LandMoveToState_Destroy, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline bool Unit_PilotTargetIs(Word self, Word a1) { return callVia<bool>(k3_007BBC10, game::exe::fn::planes::BSP_Unit_PilotTargetIs, self, {a1}); }
}
}
