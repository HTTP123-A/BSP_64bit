#pragma once
#include "h794750_types.h"

namespace game::h794750 {

namespace exe {
inline bool isFinite(double value) {
    u32 words[2];
    std::memcpy(words, &value, sizeof(words));
    return call<s32>(0xBFA4EC, 0, {words[0], words[1]}) != 0;
}
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline float Geometry_AsinClamped(float a1) { return callFloat(0x42CF10, 0, {a1}); }
inline float Math_SubtractWrappedAngle(float a1, float a2) { return callFloat(0x438B10, 0, {a1, a2}); }
}
}
