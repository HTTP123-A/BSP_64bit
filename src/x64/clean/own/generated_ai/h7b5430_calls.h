#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7b5430_types.h"

namespace game::h7b5430 {

namespace exe {
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, game::exe::fn::ai::BSP_BotTask_CommandedHeading, self); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, self, {a1, a2}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline s32 BotApproachRocket_SetLeadFromFlightTime(Word self, Word a1) { return callVia<s32>(k3_007B5390, game::exe::fn::render::BSP_BotApproachRocket_SetLeadFromFlightTime, self, {a1}); }
inline s32 BotApproachRocket_GetBodyAimOffset(Word self, Word a1) { return callVia<s32>(k3_007B5400, game::exe::fn::weapons::BSP_BotApproachRocket_GetBodyAimOffset, self, {a1}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline s32 Rocket_SetHomingTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0080AA20, game::exe::fn::weapons::BSP_Rocket_SetHomingTarget, self, {a1, a2, a3}); }
}
}
