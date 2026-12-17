// xeffects95be70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects95be70e_types.h"

namespace game::xeffects95be70e {
constexpr u32 kImport_DeleteCriticalSection = game::exe::var::scene::endLock;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_Node = game::exe::vtable::EffectsModel;   // table of functions
constexpr u32 kText_FloatingParticles = game::exe::var::text::FloatingParticles;   // "FloatingParticles"
constexpr u32 kText_ParticleFloating_mshd = game::exe::var::text::ParticleFloating_mshd;   // "ParticleFloating.mshd"
constexpr u32 kText_ParticleFloating_mvfm = game::exe::var::text::ParticleFloating_mvfm;   // "ParticleFloating.mvfm"
constexpr u32 kText_cColorBurn = game::exe::var::text::cColorBurn;   // "cColorBurn"
constexpr u32 kText_cCustInvWorldMat = game::exe::var::text::cCustInvWorldMat;   // "cCustInvWorldMat"
constexpr u32 kText_cCustWorldMat = game::exe::var::text::cCustWorldMat;   // "cCustWorldMat"
constexpr u32 kText_cDepthSampleOffset = game::exe::var::text::cDepthSampleOffset;   // "cDepthSampleOffset"
inline s32& g_CE2210 = global<s32>(game::exe::var::imports::leaveCriticalSection);
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<FoliageGroupManager>& g_F8C274 = global<Ref<FoliageGroupManager>>(game::exe::var::effects::particleWorld);
inline s32& g_F8C280 = global<s32>(game::exe::var::data::data_F8C280);
inline Ref<Object_18>& g_F8C284 = global<Ref<Object_18>>(game::exe::var::data::data_F8C284);
inline s32& g_F8D2C8 = global<s32>(game::exe::var::effects::modelCount);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(game::exe::var::mission::renderer);
inline Ref<ShadowTextureOwner>& g_F8D39C = global<Ref<ShadowTextureOwner>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 FoliageGroupManager_RegisterWeakModel(Word self, Word a1) { return callVia<s32>(k3_00AF0950, game::exe::fn::models::BSP_FoliageGroupManager_RegisterWeakModel, self, {a1}); }
inline s32 NativeParticleResources_GetIndexStream(Word self) { return callVia<s32>(k3_00AF10A0, game::exe::fn::files::BSP_NativeParticleResources_GetIndexStream, self); }
inline s32 NativeParticleResources_GetVertexDescriptor(Word self) { return callVia<s32>(k3_00AF10B0, game::exe::fn::render::BSP_NativeParticleResources_GetVertexDescriptor, self); }
inline s32 NativeParticleResources_GetMaterialVariant(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AF10F0, game::exe::fn::render::BSP_NativeParticleResources_GetMaterialVariant, self, {a1, a2}); }
inline s32 NativeParticleResources_GetSecondaryMaterial(Word self) { return callVia<s32>(k3_00AF1120, game::exe::fn::render::BSP_NativeParticleResources_GetSecondaryMaterial, self); }
inline Object_15* function_AF1130(Word self) { return callVia<Object_15*>(k3_00AF1130, game::exe::fn::other::fn_AF1130, self); }
inline s32 NativeTracelinePool_AllocateRawSlot(Word self) { return callVia<s32>(k3_00AF32F0, game::exe::fn::other::BSP_NativeTracelinePool_AllocateRawSlot, self); }
inline s32 NativeParticleVariant_Prepare(Word self) { return callVia<s32>(k3_00AF40E0, game::exe::fn::effects::BSP_NativeParticleVariant_Prepare, self); }
inline s32 NativeParticleEmitterPointers_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AF6120, game::exe::fn::effects::BSP_NativeParticleEmitterPointers_Reserve, self, {a1}); }
inline s32 NativeParticleModelArrays_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AFD2E0, game::exe::fn::models::BSP_NativeParticleModelArrays_Construct, self, {a1, a2}); }
inline s32 NativeParticleEmitter_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AFF5F0, game::exe::fn::effects::BSP_NativeParticleEmitter_Construct, self, {a1, a2}); }
inline s32 ShadowTextureOwner_GetTexture(Word self) { return callVia<s32>(k3_00B0D130, game::exe::fn::effects::shipShadow, self); }
inline s32 NativeShadowTextureOwner_GetMapTexture(Word self) { return callVia<s32>(k3_00B0D140, game::exe::fn::effects::mapShadow, self); }
inline Material* Material_AllocateRawSlot() { return callVia<Material*>(k3_00B18780, game::exe::fn::material::take, 0); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterMatrixParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B40, game::exe::fn::render::matrix, self, {a1, a2}); }
inline Material* Material_CloneConstruct(Word self, Word a1) { return callVia<Material*>(k3_00B18B60, game::exe::fn::material::copyConstruct, self, {a1}); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<GeneratedModel*>(k3_00B4C700, game::exe::fn::render::BSP_D3D9Renderer_CreateGeneratedModel, self, edx_, {a1, a2, a3, a4, a5}); }
inline Object_16* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_16*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return callVia<s32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return callVia<s32>(k3_00B73C60, game::exe::fn::menu::appendSection, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return callVia<s32>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return callVia<s32>(k3_00B864C0, game::exe::fn::section::setMaterial, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return callVia<s32>(k3_00B865A0, game::exe::fn::menu::rebuildLayout, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, self, {a1, a2}); }
inline DrawSection* DrawSection_Create() { return callVia<DrawSection*>(k3_00533FA0, game::exe::fn::menu::createSection, 0); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, game::exe::fn::models::BSP_NativeNode_SetHierarchyMask, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_11>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<Ref<Object_11>*>(k3_008687C0, game::exe::fn::effect::startOnNode, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 UnitInstance_ReleaseDamageStateInstance(Word self) { return callVia<s32>(k3_008797B0, game::exe::fn::other::BSP_UnitInstance_ReleaseDamageStateInstance, self); }
inline u32 function_958F10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_00958F10, game::exe::fn::effects::fn_958F10, self, {a1, a2, a3, a4, a5}); }
inline u32 function_95B130(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_0095B130, game::exe::fn::effects::ElementVector_InsertCopies, self, {a1, a2, a3, a4}); }
inline u32 function_95BE70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18) { return callVia<u32>(k3_0095BE70, game::exe::fn::effects::fn_95BE70, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18}); }
}
}
