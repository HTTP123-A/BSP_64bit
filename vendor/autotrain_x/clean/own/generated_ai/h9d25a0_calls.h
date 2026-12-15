#pragma once
#include "h9d25a0_types.h"

namespace game::h9d25a0 {

namespace exe {
inline float BotApproachTorpedo_TimeToTarget(Word self) { return callFloat(0x9D1500, self); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return call<s32>(0x7BBBA0, self); }
}
}
