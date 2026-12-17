// xscene7077b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7077b0e_types.h"

namespace game::xscene7077b0e {
constexpr u32 kTable_FishSchoolDesc = game::exe::var::rdata::rdata_CFD414;   // table of functions
constexpr u32 kTable_FishSchoolModel = game::exe::var::rdata::rdata_CFD3A8;   // table of functions
constexpr u32 kText_FishSchool = game::exe::var::text::FishSchool;   // "FishSchool"
constexpr u32 kText_Fish_01_tga = game::exe::var::text::Fish_01_tga;   // "Fish_01.tga"
constexpr u32 kText_Fish_02_tga = game::exe::var::text::Fish_02_tga;   // "Fish_02.tga"
constexpr u32 kText_Fish_03_tga = game::exe::var::text::Fish_03_tga;   // "Fish_03.tga"
constexpr u32 kText_Fish_04_tga = game::exe::var::text::Fish_04_tga;   // "Fish_04.tga"
constexpr u32 kText_Fish_05_tga = game::exe::var::text::Fish_05_tga;   // "Fish_05.tga"
constexpr u32 kText_Zaszlok_tga = game::exe::var::text::Zaszlok_tga;   // "Zaszlok.tga"
constexpr u32 kText_fish_mshd = game::exe::var::text::fish_mshd;   // "fish.mshd"
constexpr u32 kText_simplecolor_mvfm = game::exe::var::text::simplecolor_mvfm;   // "simplecolor.mvfm"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_31>& g_E188A8 = global<Ref<Object_31>>(game::exe::var::theGame);
inline Ref<Object_38>& g_F8D394 = global<Ref<Object_38>>(game::exe::var::mission::renderer);
namespace exe {
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline Material* Material_ConstructWithEffect(Word self, Word a1) { return callVia<Material*>(k3_00B18900, game::exe::fn::render::BSP_Material_ConstructWithEffect, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 NativeParticleGeometry_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B72650, game::exe::fn::effects::BSP_NativeParticleGeometry_SetBounds, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return callVia<s32>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 MeshElement_SetBounds(Word self, Word a1) { return callVia<s32>(k3_00B855B0, game::exe::fn::models::BSP_MeshElement_SetBounds, self, {a1}); }
inline DrawSection* DrawSection_Construct(Word self) { return callVia<DrawSection*>(k3_00B857F0, game::exe::fn::render::startSection, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return callVia<DrawSection*>(k3_00B85EE0, game::exe::fn::section::take, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return callVia<s32>(k3_0042B260, game::exe::fn::math::normalize, self); }
inline s32 FishSchoolModel_Destruct(Word self) { return callVia<s32>(k3_00707570, game::exe::fn::models::BSP_FishSchoolModel_Destruct, self); }
inline s32 FishSchoolPool_Free(Word self, Word a1) { return callVia<s32>(k3_007079A0, game::exe::fn::fishSchoolPool::free, self, {a1}); }
inline GeneratedModel* FishSchoolPool_Allocate(Word self) { return callVia<GeneratedModel*>(k3_00708920, game::exe::fn::other::BSP_FishSchoolPool_Allocate, self); }
inline FishSchoolParams* FishSchoolParams_InitDefaults(Word self, Word ebx_) { return callWith<FishSchoolParams*>(game::exe::fn::app::BSP_FishSchoolParams_InitDefaults, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FishSchoolParams_Assign(Word self, Word a1) { return callVia<s32>(k3_00708C60, game::exe::fn::other::BSP_FishSchoolParams_Assign, self, {a1}); }
inline s32 FishSchoolModel_BuildGeometry(Word self, Word a1) { return callVia<s32>(k3_00708D20, game::exe::fn::models::BSP_FishSchoolModel_BuildGeometry, self, {a1}); }
inline s32 FishSchoolModel_Init(Word self, Word a1) { return callVia<s32>(k3_00709310, game::exe::fn::models::BSP_FishSchoolModel_Init, self, {a1}); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, game::exe::fn::models::BSP_NativeNode_SetHierarchyMask, self, {a1}); }
inline s32 FlagPool_Free(Word self, Word a1) { return callVia<s32>(k3_0070ACB0, game::exe::fn::flagPool::free, self, {a1}); }
inline s32 FlagModel_Destruct(Word self) { return callVia<s32>(k3_0070B2C0, game::exe::fn::models::BSP_FlagModel_Destruct, self); }
inline s32 FlagModel_BuildMaterial(Word self, Word a1, Word a2) { return callVia<s32>(k3_0070B9D0, game::exe::fn::render::BSP_FlagModel_BuildMaterial, self, {a1, a2}); }
}
}
