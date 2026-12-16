#pragma once
#include "h794130_types.h"

namespace game::h794130 {

namespace exe {
inline void EntityPose_RefreshWorld(Word self) { call(game::exe::fn::entity::refreshWorld, self); }
inline float Vector3f_Length(Word self) { return callFloat(game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Geometry_AsinClamped(float a1) { return callFloat(game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
}
}
