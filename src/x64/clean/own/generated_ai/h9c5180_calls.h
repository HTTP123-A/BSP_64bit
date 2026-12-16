#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9c5180_types.h"

namespace game::h9c5180 {

namespace exe {
inline float BotDiveBomb_AimHeading(Word self) { return callFloat(0x9C4F80, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return callVia<s32>(k3_007C1DB0, 0x7C1DB0, self); }
}
}
