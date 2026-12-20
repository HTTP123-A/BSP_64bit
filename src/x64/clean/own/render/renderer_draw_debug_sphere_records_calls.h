#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "renderer_draw_debug_sphere_records_types.h"

namespace game::render_renderer_draw_debug_sphere_records {
inline Ref<FrameObjects>& g_frameObjects = owners::renderEntries<Ref<FrameObjects>>();
namespace exe {
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B229D0, game::exe::fn::render::BSP_RendererRecords24_Reserve, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B46A70, game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, self, edx_); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<GeneratedModel*>(k3_00B4C700, game::exe::fn::render::BSP_D3D9Renderer_CreateGeneratedModel, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_00B51A20, game::exe::fn::render::BSP_RenderEntry_Initialize, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline Object_9* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_9*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline Object_11* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_11*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
