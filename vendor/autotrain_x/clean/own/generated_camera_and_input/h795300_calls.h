#pragma once
#include "h795300_types.h"

namespace game::h795300 {
inline Vec3& g_worldUp = global<Vec3>(0xF8758C);
namespace exe {
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline void Matrix_OrthonormalizeBasisRows(Word self) { call(0x85DC80, self); }
}
}
