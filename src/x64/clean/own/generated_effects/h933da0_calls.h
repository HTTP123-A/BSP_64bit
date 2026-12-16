#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h933da0_types.h"

namespace game::h933da0 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloat(0xBD2F10, self, {low, high}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { call(0x4142E0, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline GameSettings* GameSettings_GetSingleton() { return call<GameSettings*>(0x424C40, 0); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word result, Word effects, Word kind, Word matrix) { return callRegisters<Ref<PointEffect>*>(0x868420, result, effects, {kind, matrix, 0, 0}); }
}
}
