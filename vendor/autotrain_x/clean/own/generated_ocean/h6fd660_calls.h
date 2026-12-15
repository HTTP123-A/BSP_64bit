#pragma once
#include "h6fd660_types.h"

namespace game::h6fd660 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline void RefPtr_Copy(Word self, Word a1) { call(0x440490, self, {a1}); }
inline void RefPtrSlot_Release(Word self) { call(0x440A30, self); }
inline void ProjectileShot_SetWaterMode(Word self, Word a1) { call(0x6E6450, self, {a1}); }
inline Vec3* GameWorld_BisectWaterCrossing(Word self, Word result, const Vec3& from, const Vec3& to) { return call<Vec3*>(0x78D1B0, self, {result, from.x, from.y, from.z, to.x, to.y, to.z}); }
inline Ref<PointEffect>* PointEffect_CreateFromMatrix(Word result, Word effects, Word kind, Word matrix) { return callRegisters<Ref<PointEffect>*>(0x868420, result, effects, {kind, matrix, 0, 0}); }
inline void MissionEntity_Kill(Word self, Word a1) { call(0x926D90, self, {a1}); }
}
}
