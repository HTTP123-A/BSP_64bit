#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h933da0_types.h"

namespace game::h933da0 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloat(game::exe::fn::random::between, self, {low, high}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { call(game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { call(game::exe::fn::entity::refreshWorld, self); }
inline GameSettings* GameSettings_GetSingleton() { return call<GameSettings*>(game::exe::fn::settings::get, 0); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word result, Word effects, Word kind, Word matrix) { return callRegisters<Ref<PointEffect>*>(game::exe::fn::effect::startAtMatrix, result, effects, {kind, matrix, 0, 0}); }
}
}
