#pragma once
#include "../generated_shared_layouts/xlayout412010e_calls.h"

namespace game::xlayout412010e::exe {
inline bool SpatialIndex_QuerySegment(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<bool>(k3_0098ADD0, game::exe::fn::hit::lineThroughTree, self, {a1, a2, a3, a4, a5}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
inline Object_17* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_17*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline s32 HitRecord_Reset(Word self) { return callVia<s32>(k3_00470470, game::exe::fn::hit::reset, self); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline Object_30* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_30*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, self); }
inline Ref<Object_23>* BulletClass_AcquireAndFinalise(Word self, Word edx_) { return callRegistersVia<Ref<Object_23>*>(k3_006EAFE0, game::exe::fn::shot::classOf, self, edx_); }
inline float GameWorld_SampleWaterHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
