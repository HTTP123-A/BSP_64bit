#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h48a6d0_types.h"

namespace game::h48a6d0 {
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
namespace exe {
inline float Camera_GetFovAspectProduct(Word self) { return callFloat(0xB6FC30, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline Object_20* SoldierGlobals_GetSingleton(Word self) { return call<Object_20*>(0x485520, self); }
inline s32 Soldier_StartAnimation(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4B0F80, self, {a1, a2, a3}); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
}
}
