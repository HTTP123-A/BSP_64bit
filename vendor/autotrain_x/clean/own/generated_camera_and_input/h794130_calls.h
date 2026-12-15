#pragma once
#include "h794130_types.h"

namespace game::h794130 {

namespace exe {
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline float Geometry_AsinClamped(float a1) { return callFloat(0x42CF10, 0, {a1}); }
}
}
