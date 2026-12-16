#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h53f2d0_types.h"

namespace game::h53f2d0 {
inline Ref<Matrix>& g_E188A8 = global<Ref<Matrix>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline UnitDebugInspector* Singleton00E19AAC_GetOrCreate(Word self) { return call<UnitDebugInspector*>(0x51F5E0, self); }
inline s32 PointEffect_SetWorldMatrix(Word self, Word a1) { return call<s32>(0x53D9C0, self, {a1}); }
inline s32 FreeCameraEffectEntry_Destruct(Word self) { return callVia<s32>(k3_0053DCE0, 0x53DCE0, self); }
inline s32 function_53EB10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0053EB10, 0x53EB10, self, {a1, a2, a3}); }
inline s32 FreeCameraEffect_Update(Word self, Word a1, Word a2) { return call<s32>(0x53EE00, self, {a1, a2}); }
inline s32 UnitDebugInspector_SetTarget(Word self, Word a1) { return call<s32>(0x6FB6A0, self, {a1}); }
inline bool function_78D6C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<bool>(k3_0078D6C0, 0x78D6C0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Explosion_ApplyRadialDamage(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0084BAD0, 0x84BAD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_9>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Ref<Object_9>*>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline bool SpatialIndex_QuerySegmentExcluding(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<bool>(0x9043A0, 0, {a1, a2, a3, a4, a5}); }
}
}
