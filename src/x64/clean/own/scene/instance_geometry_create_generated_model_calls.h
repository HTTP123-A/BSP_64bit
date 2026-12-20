#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "instance_geometry_create_generated_model_types.h"

namespace game::scene_instance_geometry_create_generated_model {
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_8>& g_F8D394 = owners::renderer<Ref<Object_8>>();
namespace exe {
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline Object_11* Material_CloneConstruct(Word self, Word a1) { return callVia<Object_11*>(k3_00B18B60, game::exe::fn::material::copyConstruct, self, {a1}); }
inline s32 InstanceGenerator_GetInstanceDeclaration(Word self) { return callVia<s32>(k3_00B556B0, game::exe::fn::other::BSP_InstanceGenerator_GetInstanceDeclaration, self); }
inline s32 InstanceGenerator_GetCombinedLayout(Word self) { return callVia<s32>(k3_00B556C0, game::exe::fn::other::BSP_InstanceGenerator_GetCombinedLayout, self); }
inline s32 Geometry_GetVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return callVia<GeneratedModel*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B85B80, game::exe::fn::render::addStream, self, {a1}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B86650, game::exe::fn::render::setLayout, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
}
}
