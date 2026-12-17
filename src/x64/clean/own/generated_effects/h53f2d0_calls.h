#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h53f2d0_types.h"

namespace game::h53f2d0 {
inline Ref<Matrix>& g_E188A8 = global<Ref<Matrix>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline UnitDebugInspector* Singleton00E19AAC_GetOrCreate(Word self) { return callVia<UnitDebugInspector*>(k3_0051F5E0, game::exe::fn::app::BSP_Singleton00E19AAC_GetOrCreate, self); }
inline s32 PointEffect_SetWorldMatrix(Word self, Word a1) { return callVia<s32>(k3_0053D9C0, game::exe::fn::shot::splash, self, {a1}); }
inline s32 FreeCameraEffectEntry_Destruct(Word self) { return callVia<s32>(k3_0053DCE0, game::exe::fn::camera::BSP_FreeCameraEffectEntry_Destruct, self); }
inline s32 function_53EB10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0053EB10, game::exe::fn::effects::fn_53EB10, self, {a1, a2, a3}); }
inline s32 FreeCameraEffect_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_0053EE00, game::exe::fn::camera::BSP_FreeCameraEffect_Update, self, {a1, a2}); }
inline s32 UnitDebugInspector_SetTarget(Word self, Word a1) { return callVia<s32>(k3_006FB6A0, game::exe::fn::ai::BSP_UnitDebugInspector_SetTarget, self, {a1}); }
inline bool function_78D6C0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<bool>(k3_0078D6C0, game::exe::fn::effects::fn_78D6C0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Explosion_ApplyRadialDamage(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0084BAD0, game::exe::fn::shot::burstDamage, self, edx_, {a1, a2, a3, a4}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_9>* PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_9>*>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline bool SpatialIndex_QuerySegmentExcluding(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_009043A0, game::exe::fn::other::BSP_SpatialIndex_QuerySegmentExcluding, 0, {a1, a2, a3, a4, a5}); }
}
}
