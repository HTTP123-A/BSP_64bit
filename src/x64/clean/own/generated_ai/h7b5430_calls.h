#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7b5430_types.h"

namespace game::h7b5430 {

namespace exe {
inline float BotTask_CommandedHeading(Word self) { return callFloatVia(k3_009A1A20, 0x9A1A20, self); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, 0x9F9E40, self, {a1}); }
inline s32 Bot_SetDirectionFromHeadingPitch(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FABE0, 0x9FABE0, self, {a1, a2}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 BotApproachRocket_SetLeadFromFlightTime(Word self, Word a1) { return callVia<s32>(k3_007B5390, 0x7B5390, self, {a1}); }
inline s32 BotApproachRocket_GetBodyAimOffset(Word self, Word a1) { return callVia<s32>(k3_007B5400, 0x7B5400, self, {a1}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 Rocket_SetHomingTarget(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0080AA20, 0x80AA20, self, {a1, a2, a3}); }
}
}
