#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h477710_types.h"

namespace game::h477710 {
constexpr u32 kText_AffectedByWind = 0xCE609C;   // "AffectedByWind"
constexpr u32 kText_Alpha = 0xCE4E8C;   // "Alpha"
constexpr u32 kText_Ambient = 0xCE60DC;   // "Ambient"
constexpr u32 kText_BlurRadius = 0xCE60B4;   // "BlurRadius"
constexpr u32 kText_Density = 0xCE60C0;   // "Density"
constexpr u32 kText_Diffuse = 0xCE60D4;   // "Diffuse"
constexpr u32 kText_InsideColor = 0xCE60F0;   // "InsideColor"
constexpr u32 kText_Scale = 0xCE60AC;   // "Scale"
constexpr u32 kText_Specular = 0xCE60C8;   // "Specular"
constexpr u32 kText_cBaseColor = 0xCE6050;   // "cBaseColor"
constexpr u32 kText_cBrad_Scale = 0xCE6020;   // "cBrad_Scale"
constexpr u32 kText_cDiffuseColor_BaranyScale = 0xCE6000;   // "cDiffuseColor_BaranyScale"
constexpr u32 kText_cRim_Back = 0xCE602C;   // "cRim_Back"
constexpr u32 kText_cSkyColor = 0xCE6044;   // "cSkyColor"
constexpr u32 kText_cSunColor = 0xCE6038;   // "cSunColor"
constexpr u32 kText_xBackPower = 0xCE605C;   // "xBackPower"
constexpr u32 kText_xBaseCol = 0xCE6090;   // "xBaseCol"
constexpr u32 kText_xRimPower = 0xCE6068;   // "xRimPower"
constexpr u32 kText_xScale = 0xCE6074;   // "xScale"
constexpr u32 kText_xSkyCol = 0xCE6084;   // "xSkyCol"
constexpr u32 kText_xSunCol = 0xCE607C;   // "xSunCol"
inline float& g_E186AC = global<float>(0xE186AC);
inline float& g_E186B0 = global<float>(0xE186B0);
inline float& g_E186B4 = global<float>(0xE186B4);
inline float& g_E186B8 = global<float>(0xE186B8);
inline float& g_E186BC = global<float>(0xE186BC);
inline float& g_E186C0 = global<float>(0xE186C0);
inline float& g_E186C4 = global<float>(0xE186C4);
inline float& g_E186C8 = global<float>(0xE186C8);
inline float& g_E186CC = global<float>(0xE186CC);
inline float& g_E186D0 = global<float>(0xE186D0);
inline float& g_E186D4 = global<float>(0xE186D4);
inline float& g_E186D8 = global<float>(0xE186D8);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline Ref<ShadowTextureOwner>& g_F8D39C = global<Ref<ShadowTextureOwner>>(0xF8D39C);
namespace exe {
inline s32 ShadowTextureOwner_GetTexture(Word self) { return callVia<s32>(k3_00B0D130, 0xB0D130, self); }
inline s32 NativeShadowTextureOwner_GetMapTexture(Word self) { return callVia<s32>(k3_00B0D140, 0xB0D140, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline s32 RenderableBounds_Reset_Provisional(Word self) { return callVia<s32>(k3_00B72B50, 0xB72B50, self); }
inline Object_17* MeshObject_GetElement(Word self, Word a1) { return call<Object_17*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return call<s32>(0xB74390, self, {a1}); }
inline RenderableBounds* GeneratedModel_GetGeometry(Word self, Word a1) { return call<RenderableBounds*>(0xB74640, self, {a1}); }
inline s32 CloudManager_RegisterNode(Word self, Word a1) { return call<s32>(0xBBD470, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline s32 CloudInstance_SetScale(Word self, Word a1) { return callVia<s32>(k3_00BBE470, 0xBBE470, self, {a1}); }
inline s32 CloudInstance_SetAlpha(Word self, Word a1) { return call<s32>(0xBBE490, self, {a1}); }
inline s32 CloudInstance_SetAmbientColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE4B0, 0xBBE4B0, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetDiffuseColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE4E0, 0xBBE4E0, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetSpecularColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE510, 0xBBE510, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetInsideColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE540, 0xBBE540, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetDensity(Word a1) { return callVia<s32>(k3_00BBE570, 0xBBE570, 0, {a1}); }
inline s32 CloudInstance_SetBlurRadius(Word a1) { return callVia<s32>(k3_00BBE590, 0xBBE590, 0, {a1}); }
inline s32 CloudInstance_SetAffectedByWind(Word self, Word a1) { return callVia<s32>(k3_00BBE5C0, 0xBBE5C0, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_19* LogicalVertexStream_ReadColour(Word self, Word a1, Word a2) { return call<Object_19*>(0x476180, self, {a1, a2}); }
inline s32 CloudParticleArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00476550, 0x476550, self, {a1}); }
inline Vec3* LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return call<Vec3*>(0x4768D0, self, {a1, a2}); }
inline s32 CloudParticleArray_Clear(Word self) { return callVia<s32>(k3_00477020, 0x477020, self); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, 0x4772C0, self, {a1}); }
inline Object_8* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_8*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, 0x48DBD0, self); }
inline Object_10* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_10*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
