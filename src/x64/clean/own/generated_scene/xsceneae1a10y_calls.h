// xsceneae1a10y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsceneae1a10y_types.h"

namespace game::xsceneae1a10y {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
namespace exe {
inline float FoliageSystem_GetScalar0C(Word self) { return callFloatVia(k3_00AD5720, game::exe::fn::ocean::BSP_FoliageSystem_GetScalar0C, self); }
inline s32 Aabb_ClassifyPlaneSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AE05E0, game::exe::fn::planes::BSP_Aabb_ClassifyPlaneSet, self, edx_, {a1, a2}); }
inline s32 FoliageEntryNode_DrawBox(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AE0A50, game::exe::fn::scene::showBushCell, self, {a1, a2}); }
inline s32 BushCell_CullAndEmitLod(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AE1A10, game::exe::fn::models::BSP_BushCell_CullAndEmitLod, self, {a1, a2}); }
inline s32 FoliageCell_ClassifyPlane(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AE2FE0, game::exe::fn::planes::BSP_FoliageCell_ClassifyPlane, self, {a1, a2, a3, a4, a5}); }
inline s32 FoliageCell_CullAndEmit(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00AE47E0, game::exe::fn::ocean::BSP_FoliageCell_CullAndEmit, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 LogicalVertex_GetPhysical(Word self) { return callVia<s32>(k3_00B48D00, game::exe::fn::render::BSP_LogicalVertex_GetPhysical, self); }
inline Object_11* D3D9LogicalVertexStream_ConstructShared(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_11*>(k3_00B4A9B0, game::exe::fn::scene::constructPart, self, {a1, a2, a3, a4}); }
inline D3D9LogicalVertexStream* LogicalVertexStream_AllocateCpuSlot() { return callVia<D3D9LogicalVertexStream*>(k3_00B4B370, game::exe::fn::render::take, 0); }
inline s32 PlaneSet_GetCount(Word self) { return callVia<s32>(k3_00B65080, game::exe::fn::planes::BSP_PlaneSet_GetCount, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Object_14* Camera_GetPlane(Word self, Word a1) { return callVia<Object_14*>(k3_00B6FDC0, game::exe::fn::planes::BSP_Camera_GetPlane, self, {a1}); }
inline PlaneSet* Camera_GetFrustum(Word self) { return callVia<PlaneSet*>(k3_00B70710, game::exe::fn::scene::cameraPlanes, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline s32 DrawSection_SetInstanceCount(Word self, Word a1) { return callVia<s32>(k3_00B85590, game::exe::fn::render::BSP_DrawSection_SetInstanceCount, self, {a1}); }
inline DrawSection* DrawSection_Construct(Word self) { return callVia<DrawSection*>(k3_00B857F0, game::exe::fn::render::startSection, self); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B85B80, game::exe::fn::render::addStream, self, {a1}); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return callVia<DrawSection*>(k3_00B85EE0, game::exe::fn::section::take, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B86650, game::exe::fn::render::setLayout, self, {a1}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
}
}
