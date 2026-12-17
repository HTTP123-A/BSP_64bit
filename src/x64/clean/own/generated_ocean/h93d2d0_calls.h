#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h93d2d0_types.h"

namespace game::h93d2d0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_bterrain_underwater_test_mshd = game::exe::var::text::bterrain_underwater_test_mshd;   // "bterrain_underwater_test.mshd"
constexpr u32 kText_cBasic___ShoreH_DirtH_SimpleDist_SimpleF = game::exe::var::text::cBasic_ShoreH_DirtH_SimpleDist_SimpleFog;   // "cBasic___ShoreH_DirtH_SimpleDist_SimpleFog"
constexpr u32 kText_cGround___slope_UV_maskUV = game::exe::var::text::cGround_slope_UV_maskUV;   // "cGround___slope_UV_maskUV"
constexpr u32 kText_cHnoise___Div_Max = game::exe::var::text::cHnoise_Div_Max;   // "cHnoise___Div_Max"
constexpr u32 kText_cOceanSize = game::exe::var::text::cOceanSize;   // "cOceanSize"
constexpr u32 kText_cShadowFade = game::exe::var::text::cShadowFade;   // "cShadowFade"
constexpr u32 kText_cSmoothMapZoomLevel = game::exe::var::text::cSmoothMapZoomLevel;   // "cSmoothMapZoomLevel"
constexpr u32 kText_cSnoise___Div_Max_UV = game::exe::var::text::cSnoise_Div_Max_UV;   // "cSnoise___Div_Max_UV"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = game::exe::var::text::cStaticShot_Size_OffsetX_OffsetY;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_cUWColor0 = game::exe::var::text::cUWColor0;   // "cUWColor0"
constexpr u32 kText_cUWColor1 = game::exe::var::text::cUWColor1;   // "cUWColor1"
constexpr u32 kText_cUW___slope_UV = game::exe::var::text::cUW_slope_UV;   // "cUW___slope_UV"
constexpr u32 kText_shaderfx_ocean_oceancolor_shfx = game::exe::var::text::shaderfx_ocean_oceancolor_shfx;   // "shaderfx/ocean/oceancolor.shfx"
constexpr u32 kText_shaderfx_ocean_oceanwavedamp_shfx = game::exe::var::text::shaderfx_ocean_oceanwavedamp_shfx;   // "shaderfx/ocean/oceanwavedamp.shfx"
constexpr u32 kText_shaderfx_ocean_shore_shfx = game::exe::var::text::shaderfx_ocean_shore_shfx;   // "shaderfx/ocean/shore.shfx"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline float& g_E1894C = global<float>(game::exe::var::data::data_E1894C);
inline float& g_E18954 = global<float>(game::exe::var::data::data_E18954);
inline float& g_F89AF4 = global<float>(game::exe::var::data::data_F89AF4);
inline float& g_F89AF8 = global<float>(game::exe::var::data::data_F89AF8);
inline float& g_F89AFC = global<float>(game::exe::var::data::data_F89AFC);
inline float& g_F89B00 = global<float>(game::exe::var::data::data_F89B00);
inline float& g_F89B04 = global<float>(game::exe::var::data::data_F89B04);
inline float& g_F89B08 = global<float>(game::exe::var::data::data_F89B08);
inline float& g_F89B0C = global<float>(game::exe::var::data::data_F89B0C);
inline float& g_F89B10 = global<float>(game::exe::var::data::data_F89B10);
inline float& g_F89B14 = global<float>(game::exe::var::data::data_F89B14);
inline float& g_F89B18 = global<float>(game::exe::var::data::data_F89B18);
inline float& g_F89B1C = global<float>(game::exe::var::data::data_F89B1C);
inline u8& g_F89B20 = global<u8>(game::exe::var::data::data_F89B20);
inline Ref<Object_13>& g_F8D394 = global<Ref<Object_13>>(game::exe::var::mission::renderer);
namespace exe {
inline Object_9* Effect_GetName(Word self) { return callVia<Object_9*>(k3_00B172D0, game::exe::fn::render::effectName, self); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AA0, game::exe::fn::effects::colourOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B00, game::exe::fn::material::registerFloat2Parameter, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Material_SetShaderAndClearParameters(Word self, Word a1) { return callVia<s32>(k3_00B19210, game::exe::fn::material::setShaderAndClearParameters, self, {a1}); }
inline s32 MeshObject_GetCount58(Word self) { return callVia<s32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_7* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_7*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return callVia<s32>(k3_00B74310, game::exe::fn::render::modelType, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return callVia<s32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 MapScene_SetupOceanMaterials(Word self, Word a1, Word a2) { return callVia<s32>(k3_0093D2D0, game::exe::fn::render::BSP_MapScene_SetupOceanMaterials, self, {a1, a2}); }
}
}
