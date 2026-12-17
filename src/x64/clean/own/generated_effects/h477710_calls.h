#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h477710_types.h"

namespace game::h477710 {
constexpr u32 kText_AffectedByWind = game::exe::var::text::AffectedByWind;   // "AffectedByWind"
constexpr u32 kText_Alpha = game::exe::var::text::Alpha;   // "Alpha"
constexpr u32 kText_Ambient = game::exe::var::text::Ambient;   // "Ambient"
constexpr u32 kText_BlurRadius = game::exe::var::text::BlurRadius;   // "BlurRadius"
constexpr u32 kText_Density = game::exe::var::text::Density;   // "Density"
constexpr u32 kText_Diffuse = game::exe::var::text::Diffuse;   // "Diffuse"
constexpr u32 kText_InsideColor = game::exe::var::text::InsideColor;   // "InsideColor"
constexpr u32 kText_Scale = game::exe::var::text::Scale;   // "Scale"
constexpr u32 kText_Specular = game::exe::var::text::Specular;   // "Specular"
constexpr u32 kText_cBaseColor = game::exe::var::text::cBaseColor;   // "cBaseColor"
constexpr u32 kText_cBrad_Scale = game::exe::var::text::cBrad_Scale;   // "cBrad_Scale"
constexpr u32 kText_cDiffuseColor_BaranyScale = game::exe::var::text::cDiffuseColor_BaranyScale;   // "cDiffuseColor_BaranyScale"
constexpr u32 kText_cRim_Back = game::exe::var::text::cRim_Back;   // "cRim_Back"
constexpr u32 kText_cSkyColor = game::exe::var::text::cSkyColor;   // "cSkyColor"
constexpr u32 kText_cSunColor = game::exe::var::text::cSunColor;   // "cSunColor"
constexpr u32 kText_xBackPower = game::exe::var::text::xBackPower;   // "xBackPower"
constexpr u32 kText_xBaseCol = game::exe::var::text::xBaseCol;   // "xBaseCol"
constexpr u32 kText_xRimPower = game::exe::var::text::xRimPower;   // "xRimPower"
constexpr u32 kText_xScale = game::exe::var::text::xScale;   // "xScale"
constexpr u32 kText_xSkyCol = game::exe::var::text::xSkyCol;   // "xSkyCol"
constexpr u32 kText_xSunCol = game::exe::var::text::xSunCol;   // "xSunCol"
inline float& g_E186AC = global<float>(game::exe::var::data::data_E186AC);
inline float& g_E186B0 = global<float>(game::exe::var::data::data_E186B0);
inline float& g_E186B4 = global<float>(game::exe::var::data::data_E186B4);
inline float& g_E186B8 = global<float>(game::exe::var::data::data_E186B8);
inline float& g_E186BC = global<float>(game::exe::var::data::data_E186BC);
inline float& g_E186C0 = global<float>(game::exe::var::data::data_E186C0);
inline float& g_E186C4 = global<float>(game::exe::var::data::data_E186C4);
inline float& g_E186C8 = global<float>(game::exe::var::data::data_E186C8);
inline float& g_E186CC = global<float>(game::exe::var::data::data_E186CC);
inline float& g_E186D0 = global<float>(game::exe::var::data::data_E186D0);
inline float& g_E186D4 = global<float>(game::exe::var::data::data_E186D4);
inline float& g_E186D8 = global<float>(game::exe::var::data::data_E186D8);
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline Ref<ShadowTextureOwner>& g_F8D39C = global<Ref<ShadowTextureOwner>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 ShadowTextureOwner_GetTexture(Word self) { return callVia<s32>(k3_00B0D130, game::exe::fn::effects::shipShadow, self); }
inline s32 NativeShadowTextureOwner_GetMapTexture(Word self) { return callVia<s32>(k3_00B0D140, game::exe::fn::effects::mapShadow, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return callVia<u32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline s32 RenderableBounds_Reset_Provisional(Word self) { return callVia<s32>(k3_00B72B50, game::exe::fn::render::BSP_RenderableBounds_Reset_Provisional, self); }
inline Object_17* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_17*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_SetLocalBounds(Word self, Word a1) { return callVia<s32>(k3_00B74390, game::exe::fn::render::modelBounds, self, {a1}); }
inline RenderableBounds* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<RenderableBounds*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 CloudManager_RegisterNode(Word self, Word a1) { return callVia<s32>(k3_00BBD470, game::exe::fn::ocean::BSP_CloudManager_RegisterNode, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return callVia<CloudManager*>(k3_00BBDDF0, game::exe::fn::ocean::BSP_Atmosphere_GetCloudManager, self); }
inline s32 CloudInstance_SetScale(Word self, Word a1) { return callVia<s32>(k3_00BBE470, game::exe::fn::ocean::BSP_CloudInstance_SetScale, self, {a1}); }
inline s32 CloudInstance_SetAlpha(Word self, Word a1) { return callVia<s32>(k3_00BBE490, game::exe::fn::cloudInstance::setAlpha, self, {a1}); }
inline s32 CloudInstance_SetAmbientColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE4B0, game::exe::fn::ocean::BSP_CloudInstance_SetAmbientColor, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetDiffuseColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE4E0, game::exe::fn::ocean::BSP_CloudInstance_SetDiffuseColor, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetSpecularColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE510, game::exe::fn::ocean::BSP_CloudInstance_SetSpecularColor, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetInsideColor(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BBE540, game::exe::fn::ocean::BSP_CloudInstance_SetInsideColor, 0, {a1, a2, a3, a4}); }
inline s32 CloudInstance_SetDensity(Word a1) { return callVia<s32>(k3_00BBE570, game::exe::fn::ocean::BSP_CloudInstance_SetDensity, 0, {a1}); }
inline s32 CloudInstance_SetBlurRadius(Word a1) { return callVia<s32>(k3_00BBE590, game::exe::fn::ocean::BSP_CloudInstance_SetBlurRadius, 0, {a1}); }
inline s32 CloudInstance_SetAffectedByWind(Word self, Word a1) { return callVia<s32>(k3_00BBE5C0, game::exe::fn::ocean::BSP_CloudInstance_SetAffectedByWind, self, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_19* LogicalVertexStream_ReadColour(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_00476180, game::exe::fn::render::BSP_LogicalVertexStream_ReadColour, self, {a1, a2}); }
inline s32 CloudParticleArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00476550, game::exe::fn::ocean::BSP_CloudParticleArray_Reserve, self, {a1}); }
inline Vec3* LogicalVertexStream_ReadPosition(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_004768D0, game::exe::fn::render::readPosition, self, {a1, a2}); }
inline s32 CloudParticleArray_Clear(Word self) { return callVia<s32>(k3_00477020, game::exe::fn::ocean::BSP_CloudParticleArray_Clear_00477020, self); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, self, {a1}); }
inline Object_8* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_8*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
inline Object_10* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_10*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
