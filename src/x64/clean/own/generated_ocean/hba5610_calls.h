#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hba5610_types.h"

namespace game::hba5610 {
constexpr u32 kFunction_BA5000 = 0xBA5000;
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_cCorner0 = 0xD63A14;   // "cCorner0"
constexpr u32 kText_cCorner1 = 0xD63A08;   // "cCorner1"
constexpr u32 kText_cCorner2 = 0xD639FC;   // "cCorner2"
constexpr u32 kText_cCorner3 = 0xD639F0;   // "cCorner3"
constexpr u32 kText_cDepthSampleOffsets = 0xD63C98;   // "cDepthSampleOffsets"
constexpr u32 kText_cFresnelParams = 0xD63CB8;   // "cFresnelParams"
constexpr u32 kText_cFrustumCorners = 0xD63DA4;   // "cFrustumCorners"
constexpr u32 kText_cFunnyMatrix = 0xD639BC;   // "cFunnyMatrix"
constexpr u32 kText_cLerpFactor = 0xD63D3C;   // "cLerpFactor"
constexpr u32 kText_cLocalReflectionTintColor = 0xD63D0C;   // "cLocalReflectionTintColor"
constexpr u32 kText_cNormalMapOffset0 = 0xD63D7C;   // "cNormalMapOffset0"
constexpr u32 kText_cNormalMapOffset1 = 0xD63D68;   // "cNormalMapOffset1"
constexpr u32 kText_cNormalMapScales = 0xD63D90;   // "cNormalMapScales"
constexpr u32 kText_cReflectionMat = 0xD63D48;   // "cReflectionMat"
constexpr u32 kText_cReflectionTintColor = 0xD63CF4;   // "cReflectionTintColor"
constexpr u32 kText_cRefractionMat = 0xD63D58;   // "cRefractionMat"
constexpr u32 kText_cRefractionTintColor = 0xD63CDC;   // "cRefractionTintColor"
constexpr u32 kText_cSkyReflectionData = 0xD63D28;   // "cSkyReflectionData"
constexpr u32 kText_cSprayTint = 0xD63C8C;   // "cSprayTint"
constexpr u32 kText_cSzorzok = 0xD63CAC;   // "cSzorzok"
constexpr u32 kText_cUWGlow = 0xD63C30;   // "cUWGlow"
constexpr u32 kText_cUWRefractionTintColor = 0xD63C38;   // "cUWRefractionTintColor"
constexpr u32 kText_cUnderWaterColor = 0xD63CC8;   // "cUnderWaterColor"
constexpr u32 kText_ocean_mshd = 0xD63DB4;   // "ocean.mshd"
constexpr u32 kText_ocean_simple_mshd = 0xD63DDC;   // "ocean_simple.mshd"
constexpr u32 kText_ocean_vertexsampler_mshd = 0xD63DC0;   // "ocean_vertexsampler.mshd"
constexpr u32 kText_oceanheightmap_mvfm = 0xD5EEEC;   // "oceanheightmap.mvfm"
constexpr u32 kText_oceanunderwater_mshd = 0xD63C50;   // "oceanunderwater.mshd"
constexpr u32 kText_oceanunderwater_vertexsampler_mshd = 0xD63C68;   // "oceanunderwater_vertexsampler.mshd"
constexpr u32 kText_projocean_mvfm = 0xD5EDD0;   // "projocean.mvfm"
inline Ref<Object_10>& g_F8D394 = global<Ref<Object_10>>(0xF8D394);
namespace exe {
inline s32 function_B17350(Word self, Word a1) { return callVia<s32>(k3_00B17350, 0xB17350, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterMatrixParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B40, self, {a1, a2}); }
inline u32 NativeTaggedB3_read_dword_14(Word self) { return call<u32>(0xB33E50, self); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline Object_9* MeshObject_Construct(Word self) { return call<Object_9*>(0xB73D70, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline bool TaggedLeaf_ReadByte0010(Word self) { return call<bool>(0xB9A500, self); }
inline s32 OceanCellGrid_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B9D490, 0xB9D490, self, {a1, a2}); }
inline s32 OceanVector12_Resize(Word self, Word a1) { return call<s32>(0xB9EF20, self, {a1}); }
inline s32 OceanWaveField_BuildProjectedGridMesh(Word self) { return call<s32>(0xBA5240, self); }
inline s32 OceanHeightGenerator_Create(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00BB3C60, 0xBB3C60, self, edx_, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
