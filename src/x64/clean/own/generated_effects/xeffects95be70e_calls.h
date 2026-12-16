// xeffects95be70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects95be70e_types.h"

namespace game::xeffects95be70e {
constexpr u32 kImport_DeleteCriticalSection = 0xCE2214;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_Node = 0xD5DA50;   // table of functions
constexpr u32 kText_FloatingParticles = 0xD5D7FC;   // "FloatingParticles"
constexpr u32 kText_ParticleFloating_mshd = 0xD5D828;   // "ParticleFloating.mshd"
constexpr u32 kText_ParticleFloating_mvfm = 0xD5D810;   // "ParticleFloating.mvfm"
constexpr u32 kText_cColorBurn = 0xD5DAC4;   // "cColorBurn"
constexpr u32 kText_cCustInvWorldMat = 0xD5DAD0;   // "cCustInvWorldMat"
constexpr u32 kText_cCustWorldMat = 0xD5DAE4;   // "cCustWorldMat"
constexpr u32 kText_cDepthSampleOffset = 0xD5DAB0;   // "cDepthSampleOffset"
inline s32& g_CE2210 = global<s32>(0xCE2210);
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<FoliageGroupManager>& g_F8C274 = global<Ref<FoliageGroupManager>>(0xF8C274);
inline s32& g_F8C280 = global<s32>(0xF8C280);
inline Ref<Object_18>& g_F8C284 = global<Ref<Object_18>>(0xF8C284);
inline s32& g_F8D2C8 = global<s32>(0xF8D2C8);
inline Ref<s32>& g_F8D394 = global<Ref<s32>>(0xF8D394);
inline Ref<ShadowTextureOwner>& g_F8D39C = global<Ref<ShadowTextureOwner>>(0xF8D39C);
namespace exe {
inline s32 FoliageGroupManager_RegisterWeakModel(Word self, Word a1) { return callVia<s32>(k3_00AF0950, 0xAF0950, self, {a1}); }
inline s32 NativeParticleResources_GetIndexStream(Word self) { return call<s32>(0xAF10A0, self); }
inline s32 NativeParticleResources_GetVertexDescriptor(Word self) { return call<s32>(0xAF10B0, self); }
inline s32 NativeParticleResources_GetMaterialVariant(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AF10F0, 0xAF10F0, self, {a1, a2}); }
inline s32 NativeParticleResources_GetSecondaryMaterial(Word self) { return call<s32>(0xAF1120, self); }
inline Object_15* function_AF1130(Word self) { return callVia<Object_15*>(k3_00AF1130, 0xAF1130, self); }
inline s32 NativeTracelinePool_AllocateRawSlot(Word self) { return call<s32>(0xAF32F0, self); }
inline s32 NativeParticleVariant_Prepare(Word self) { return call<s32>(0xAF40E0, self); }
inline s32 NativeParticleEmitterPointers_Reserve(Word self, Word a1) { return call<s32>(0xAF6120, self, {a1}); }
inline s32 NativeParticleModelArrays_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AFD2E0, 0xAFD2E0, self, {a1, a2}); }
inline s32 NativeParticleEmitter_Construct(Word self, Word a1, Word a2) { return call<s32>(0xAFF5F0, self, {a1, a2}); }
inline s32 ShadowTextureOwner_GetTexture(Word self) { return callVia<s32>(k3_00B0D130, 0xB0D130, self); }
inline s32 NativeShadowTextureOwner_GetMapTexture(Word self) { return callVia<s32>(k3_00B0D140, 0xB0D140, self); }
inline Material* Material_AllocateRawSlot() { return call<Material*>(0xB18780, 0); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Material_RegisterMatrixParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B40, self, {a1, a2}); }
inline Material* Material_CloneConstruct(Word self, Word a1) { return call<Material*>(0xB18B60, self, {a1}); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<GeneratedModel*>(0xB4C700, self, edx_, {a1, a2, a3, a4, a5}); }
inline Object_16* MeshObject_GetElement(Word self, Word a1) { return call<Object_16*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, 0x7099C0, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_11>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<Ref<Object_11>*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 UnitInstance_ReleaseDamageStateInstance(Word self) { return callVia<s32>(k3_008797B0, 0x8797B0, self); }
inline u32 function_958F10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_00958F10, 0x958F10, self, {a1, a2, a3, a4, a5}); }
inline u32 function_95B130(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_0095B130, 0x95B130, self, {a1, a2, a3, a4}); }
inline u32 function_95BE70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18) { return callVia<u32>(k3_0095BE70, 0x95BE70, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18}); }
}
}
