#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h77b280_types.h"

namespace game::h77b280 {
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline s32* const table_F1B04C = &global<s32>(0xF1B04C);
inline s32* const table_F1B050 = &global<s32>(0xF1B050);
inline Ref<Object_2>* const table_F27150 = &global<Ref<Object_2>>(0xF27150);
inline Ref<EntityPose>* const table_F57150 = &global<Ref<EntityPose>>(0xF57150);
inline u8& g_F87150 = global<u8>(0xF87150);
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vec3*>(0x427EB0, self); }
inline s32 Vector3f_DivideByScalarInPlace(Word self, Word a1) { return callVia<s32>(k3_0042AE80, 0x42AE80, self, {a1}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline float function_7789D0(Word a1) { return callFloatVia(k3_007789D0, 0x7789D0, 0, {a1}); }
inline bool PlayerRecord_HasRecentCameraState(Word self) { return callVia<bool>(k3_007F7CD0, 0x7F7CD0, self); }
}
}
