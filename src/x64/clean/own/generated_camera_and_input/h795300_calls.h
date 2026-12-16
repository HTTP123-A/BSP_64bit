#pragma once
#include "h795300_types.h"

namespace game::h795300 {
inline Vec3& g_worldUp = global<Vec3>(game::exe::var::data::data_F8758C);
namespace exe {
inline void EntityPose_RefreshWorld(Word self) { call(game::exe::fn::entity::refreshWorld, self); }
inline float Vector3f_Length(Word self) { return callFloat(game::exe::fn::other::BSP_Vector3f_Length, self); }
inline void Matrix_OrthonormalizeBasisRows(Word self) { call(game::exe::fn::math::makeSquare, self); }
}
}
