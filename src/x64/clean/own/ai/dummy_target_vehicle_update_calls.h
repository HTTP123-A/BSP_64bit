#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "dummy_target_vehicle_update_types.h"

namespace game::ai_dummy_target_vehicle_update {

namespace exe {
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline float function_B6DC90(Word self, Word a1) { return callFloatVia(k3_00B6DC90, game::exe::fn::shared::fn_B6DC90, self, {a1}); }
inline s32 UnitInstance_UpdateTimers(Word self, Word a1) { return callVia<s32>(k3_00956600, game::exe::fn::ship::updateFort, self, {a1}); }
}
}
