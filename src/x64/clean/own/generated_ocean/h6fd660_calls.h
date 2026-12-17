#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6fd660_types.h"

namespace game::h6fd660 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline void RefPtr_Copy(Word self, Word a1) { callVia<u32>(k3_00440490, game::exe::fn::shared::fn_440490, self, {a1}); }
inline void RefPtrSlot_Release(Word self) { callVia<u32>(k3_00440A30, game::exe::fn::planes::releaseEffect, self); }
inline void ProjectileShot_SetWaterMode(Word self, Word a1) { callVia<u32>(k3_006E6450, game::exe::fn::ocean::BSP_ProjectileShot_SetWaterMode, self, {a1}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word result, const Vec3& from, const Vec3& to) { return callVia<Vec3*>(k3_0078D1B0, game::exe::fn::sea::meetWave, self, {result, from.x, from.y, from.z, to.x, to.y, to.z}); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word result, Word effects, Word kind, Word matrix) { return callRegistersVia<Ref<PointEffect>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, result, effects, {kind, matrix, 0, 0}); }
inline void MissionEntity_Kill(Word self, Word a1) { callVia<u32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
