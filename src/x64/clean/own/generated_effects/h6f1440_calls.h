#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6f1440_types.h"

namespace game::h6f1440 {
constexpr u32 kTable_FogCloudModel = game::exe::var::rdata::rdata_CFAD10;   // table of functions
constexpr u32 kText_Tej = game::exe::var::text::Tej;   // "Tej"
constexpr u32 kText_alphachannel_mshd = game::exe::var::text::alphachannel_mshd;   // "alphachannel.mshd"
constexpr u32 kText_cloud_dds = game::exe::var::text::cloud_dds;   // "cloud.dds"
constexpr u32 kText_simplecolor_mvfm = game::exe::var::text::simplecolor_mvfm;   // "simplecolor.mvfm"
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Device>& g_device = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline Material* Material_AllocateRawSlot() { return call<Material*>(game::exe::fn::material::take, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
inline void Material_SetTextureSlot(Word self, Word a1, Word a2) { call(game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline void Node_PropagateRootRegistration(Word self, Word a1) { call(game::exe::fn::ship::initModel, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(game::exe::fn::effects::part, self, {a1}); }
inline Geometry* MeshObject_AllocationContextEntry() { return call<Geometry*>(game::exe::fn::menu::allocateMesh, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { call(game::exe::fn::menu::setNumbers, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { call(game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline void MeshObject_ClearDrawSectionOwners(Word self) { call(game::exe::fn::mesh::forgetSections, self); }
inline void Geometry_AppendDrawSection(Word self, Word a1) { call(game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(game::exe::fn::menu::constructMesh, self); }
inline void GeneratedModel_Construct(Word self, Word a1) { call(game::exe::fn::effects::generatedModel, self, {a1}); }
inline void GeneratedModel_SetGeometry(Word self, Word a1, Word a2, float a3, float a4) { call(game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(game::exe::fn::render::startSection, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(game::exe::fn::section::take, 0); }
inline void DrawSection_SetMaterial(Word self, Word a1) { call(game::exe::fn::section::setMaterial, self, {a1}); }
inline void NativeString_AssignText(Word self, Word text) { callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {text}); }
inline FogCloudModel* FogCloudModelPool_AllocateSlot(Word self) { return call<FogCloudModel*>(game::exe::fn::render::BSP_FogCloudModelPool_AllocateSlot, self); }
}
}
