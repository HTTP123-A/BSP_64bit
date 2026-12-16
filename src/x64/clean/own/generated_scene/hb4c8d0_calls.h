#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb4c8d0_types.h"

namespace game::hb4c8d0 {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_8>& g_F8D394 = global<Ref<Object_8>>(game::exe::var::mission::renderer);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(game::exe::fn::material::take, 0); }
inline Object_11* Material_CloneConstruct(Word self, Word a1) { return call<Object_11*>(game::exe::fn::material::copyConstruct, self, {a1}); }
inline s32 InstanceGenerator_GetInstanceDeclaration(Word self) { return call<s32>(game::exe::fn::other::BSP_InstanceGenerator_GetInstanceDeclaration, self); }
inline s32 InstanceGenerator_GetCombinedLayout(Word self) { return callVia<s32>(k3_00B556C0, game::exe::fn::other::BSP_InstanceGenerator_GetCombinedLayout, self); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return call<s32>(game::exe::fn::effects::vertexStream, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(game::exe::fn::menu::constructMesh, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return call<s32>(game::exe::fn::render::addStream, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return call<s32>(game::exe::fn::render::setLayout, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(game::exe::fn::menu::createSection, 0); }
}
}
