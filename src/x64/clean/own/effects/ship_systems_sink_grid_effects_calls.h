#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_systems_sink_grid_effects_types.h"

namespace game::effects_ship_systems_sink_grid_effects {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
namespace exe {
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {low, high}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { callVia<u32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline GameSettings* GameSettings_GetSingleton() { return callVia<GameSettings*>(k3_00424C40, game::exe::fn::settings::get, 0); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word result, Word effects, Word kind, Word matrix) { return callRegistersVia<Ref<PointEffect>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, result, effects, {kind, matrix, 0, 0}); }
}
}
