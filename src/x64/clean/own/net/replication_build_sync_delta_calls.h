#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "replication_build_sync_delta_types.h"

namespace game::net_replication_build_sync_delta {
inline Ref<Object_8>& g_E188A8 = owners::game<Ref<Object_8>>();
inline s32* const table_F1B04C = &global<s32>(game::exe::var::data::data_F1B04C);
inline s32* const table_F1B050 = &global<s32>(game::exe::var::data::data_F1B050);
inline Ref<Object_2>* const table_F27150 = &global<Ref<Object_2>>(game::exe::var::data::data_F27150);
inline Ref<EntityPose>* const table_F57150 = &global<Ref<EntityPose>>(game::exe::var::data::data_F57150);
inline u8& g_F87150 = global<u8>(game::exe::var::data::data_F87150);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 Vector3f_DivideByScalarInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE80, game::exe::fn::other::BSP_Vector3f_DivideByScalarInPlace, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline float function_7789D0(Word a1) { return callFloatVia(k3_007789D0, game::exe::fn::network::fn_7789D0, 0, {a1}); }
inline bool PlayerRecord_HasRecentCameraState(Word self) { return callVia<bool>(k3_007F7CD0, game::exe::fn::camera::BSP_PlayerRecord_HasRecentCameraState, self); }
}
}
