// xoceanba44f0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xoceanba44f0y_types.h"

namespace game::xoceanba44f0y {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_WaterParticle_mshd = game::exe::var::text::WaterParticle_mshd;   // "WaterParticle.mshd"
constexpr u32 kText_WaterParticle_mvfm = game::exe::var::text::WaterParticle_mvfm;   // "WaterParticle.mvfm"
constexpr u32 kText_WaterParticles = game::exe::var::text::WaterParticles;   // "WaterParticles"
constexpr u32 kText_cColor = game::exe::var::text::cColor;   // "cColor"
constexpr u32 kText_cMyTime = game::exe::var::text::cMyTime;   // "cMyTime"
constexpr u32 kText_cTex1 = game::exe::var::text::cTex1;   // "cTex1"
constexpr u32 kText_cTex2 = game::exe::var::text::cTex2;   // "cTex2"
constexpr u32 kText_cVolumeCorner = game::exe::var::text::cVolumeCorner;   // "cVolumeCorner"
constexpr u32 kText_cVolumeSize = game::exe::var::text::cVolumeSize;   // "cVolumeSize"
constexpr u32 kText_projocean_mvfm = game::exe::var::text::projocean_mvfm;   // "projocean.mvfm"
inline s32& g_0 = global<s32>(0x0);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u32& g_E13A88 = global<u32>(game::exe::var::ocean::dustRandomState);
inline u32* const table_E13A8C = &global<u32>(game::exe::var::data::data_E13A8C);
inline u8& g_E1444C = global<u8>(game::exe::var::data::data_E1444C);
inline u8& g_E1444D = global<u8>(game::exe::var::data::data_E1444D);
inline Ref<Object_28>& g_F8D394 = global<Ref<Object_28>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 MeshObject_ClearDrawSectionOwners(Word self) { return callVia<s32>(k3_00B73C10, game::exe::fn::mesh::forgetSections, self); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return callVia<GeneratedModel*>(k3_00B74EB0, game::exe::fn::menu::allocateNode, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline DrawSection* DrawSection_Construct(Word self) { return callVia<DrawSection*>(k3_00B857F0, game::exe::fn::render::startSection, self); }
inline s32 DrawSection_AppendVertexStream(Word self, Word a1) { return callVia<s32>(k3_00B85B80, game::exe::fn::render::addStream, self, {a1}); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return callVia<DrawSection*>(k3_00B85EE0, game::exe::fn::section::take, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_SetVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B86650, game::exe::fn::render::setLayout, self, {a1}); }
inline Object_6* OceanHeightGenerator_GetCurrentStream(Word self) { return callVia<Object_6*>(k3_00BA7080, game::exe::fn::files::BSP_OceanHeightGenerator_GetCurrentStream, self); }
inline s32 RandomState_Refill(Word self) { return callVia<s32>(k3_00BF0D20, game::exe::fn::other::BSP_RandomState_Refill, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
