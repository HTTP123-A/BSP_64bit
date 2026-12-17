#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hba5610_types.h"

namespace game::hba5610 {
constexpr u32 kFunction_BA5000 = game::exe::fn::ocean::fn_BA5000;
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_cCorner0 = game::exe::var::text::cCorner0;   // "cCorner0"
constexpr u32 kText_cCorner1 = game::exe::var::text::cCorner1;   // "cCorner1"
constexpr u32 kText_cCorner2 = game::exe::var::text::cCorner2;   // "cCorner2"
constexpr u32 kText_cCorner3 = game::exe::var::text::cCorner3;   // "cCorner3"
constexpr u32 kText_cDepthSampleOffsets = game::exe::var::text::cDepthSampleOffsets;   // "cDepthSampleOffsets"
constexpr u32 kText_cFresnelParams = game::exe::var::text::cFresnelParams;   // "cFresnelParams"
constexpr u32 kText_cFrustumCorners = game::exe::var::text::cFrustumCorners;   // "cFrustumCorners"
constexpr u32 kText_cFunnyMatrix = game::exe::var::text::cFunnyMatrix;   // "cFunnyMatrix"
constexpr u32 kText_cLerpFactor = game::exe::var::text::cLerpFactor;   // "cLerpFactor"
constexpr u32 kText_cLocalReflectionTintColor = game::exe::var::text::cLocalReflectionTintColor;   // "cLocalReflectionTintColor"
constexpr u32 kText_cNormalMapOffset0 = game::exe::var::text::cNormalMapOffset0;   // "cNormalMapOffset0"
constexpr u32 kText_cNormalMapOffset1 = game::exe::var::text::cNormalMapOffset1;   // "cNormalMapOffset1"
constexpr u32 kText_cNormalMapScales = game::exe::var::text::cNormalMapScales;   // "cNormalMapScales"
constexpr u32 kText_cReflectionMat = game::exe::var::text::cReflectionMat;   // "cReflectionMat"
constexpr u32 kText_cReflectionTintColor = game::exe::var::text::cReflectionTintColor;   // "cReflectionTintColor"
constexpr u32 kText_cRefractionMat = game::exe::var::text::cRefractionMat;   // "cRefractionMat"
constexpr u32 kText_cRefractionTintColor = game::exe::var::text::cRefractionTintColor;   // "cRefractionTintColor"
constexpr u32 kText_cSkyReflectionData = game::exe::var::text::cSkyReflectionData;   // "cSkyReflectionData"
constexpr u32 kText_cSprayTint = game::exe::var::text::cSprayTint;   // "cSprayTint"
constexpr u32 kText_cSzorzok = game::exe::var::text::cSzorzok;   // "cSzorzok"
constexpr u32 kText_cUWGlow = game::exe::var::text::cUWGlow;   // "cUWGlow"
constexpr u32 kText_cUWRefractionTintColor = game::exe::var::text::cUWRefractionTintColor;   // "cUWRefractionTintColor"
constexpr u32 kText_cUnderWaterColor = game::exe::var::text::cUnderWaterColor;   // "cUnderWaterColor"
constexpr u32 kText_ocean_mshd = game::exe::var::text::ocean_mshd;   // "ocean.mshd"
constexpr u32 kText_ocean_simple_mshd = game::exe::var::text::ocean_simple_mshd;   // "ocean_simple.mshd"
constexpr u32 kText_ocean_vertexsampler_mshd = game::exe::var::text::ocean_vertexsampler_mshd;   // "ocean_vertexsampler.mshd"
constexpr u32 kText_oceanheightmap_mvfm = game::exe::var::text::oceanheightmap_mvfm;   // "oceanheightmap.mvfm"
constexpr u32 kText_oceanunderwater_mshd = game::exe::var::text::oceanunderwater_mshd;   // "oceanunderwater.mshd"
constexpr u32 kText_oceanunderwater_vertexsampler_mshd = game::exe::var::text::oceanunderwater_vertexsampler_mshd;   // "oceanunderwater_vertexsampler.mshd"
constexpr u32 kText_projocean_mvfm = game::exe::var::text::projocean_mvfm;   // "projocean.mvfm"
inline Ref<Object_10>& g_F8D394 = global<Ref<Object_10>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 function_B17350(Word self, Word a1) { return callVia<s32>(k3_00B17350, game::exe::fn::ocean::fn_B17350, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18A40, game::exe::fn::menu::setOwner, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterMatrixParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B40, game::exe::fn::render::matrix, self, {a1, a2}); }
inline u32 NativeTaggedB3_read_dword_14(Word self) { return callVia<u32>(k3_00B33E50, game::exe::fn::other::BSP_NativeTaggedB3_read_dword_14_00b33e50, self); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline Object_9* MeshObject_Construct(Word self) { return callVia<Object_9*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline bool TaggedLeaf_ReadByte0010(Word self) { return callVia<bool>(k3_00B9A500, game::exe::fn::other::BSP_TaggedLeaf_ReadByte0010_00b9a500, self); }
inline s32 OceanCellGrid_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B9D490, game::exe::fn::ocean::BSP_OceanCellGrid_Resize, self, {a1, a2}); }
inline s32 OceanVector12_Resize(Word self, Word a1) { return callVia<s32>(k3_00B9EF20, game::exe::fn::ocean::BSP_OceanVector12_Resize, self, {a1}); }
inline s32 OceanWaveField_BuildProjectedGridMesh(Word self) { return callVia<s32>(k3_00BA5240, game::exe::fn::models::BSP_OceanWaveField_BuildProjectedGridMesh, self); }
inline s32 OceanHeightGenerator_Create(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BB3C60, game::exe::fn::ocean::BSP_OceanHeightGenerator_Create, self, edx_, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Material* Material_CreateForEffectName(Word self) { return callVia<Material*>(k3_00535320, game::exe::fn::menu::createMaterial, self); }
}
}
