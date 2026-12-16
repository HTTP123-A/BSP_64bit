#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h93d2d0_types.h"

namespace game::h93d2d0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_bterrain_underwater_test_mshd = 0xD19784;   // "bterrain_underwater_test.mshd"
constexpr u32 kText_cBasic___ShoreH_DirtH_SimpleDist_SimpleF = 0xD0E608;   // "cBasic___ShoreH_DirtH_SimpleDist_SimpleFog"
constexpr u32 kText_cGround___slope_UV_maskUV = 0xD0E5C0;   // "cGround___slope_UV_maskUV"
constexpr u32 kText_cHnoise___Div_Max = 0xD0E5DC;   // "cHnoise___Div_Max"
constexpr u32 kText_cOceanSize = 0xD19764;   // "cOceanSize"
constexpr u32 kText_cShadowFade = 0xCF0100;   // "cShadowFade"
constexpr u32 kText_cSmoothMapZoomLevel = 0xD19770;   // "cSmoothMapZoomLevel"
constexpr u32 kText_cSnoise___Div_Max_UV = 0xD0E5F0;   // "cSnoise___Div_Max_UV"
constexpr u32 kText_cStaticShot_Size_OffsetX_OffsetY = 0xD0E634;   // "cStaticShot_Size_OffsetX_OffsetY"
constexpr u32 kText_cUWColor0 = 0xD0E5A4;   // "cUWColor0"
constexpr u32 kText_cUWColor1 = 0xD0E598;   // "cUWColor1"
constexpr u32 kText_cUW___slope_UV = 0xD0E5B0;   // "cUW___slope_UV"
constexpr u32 kText_shaderfx_ocean_oceancolor_shfx = 0xD197C0;   // "shaderfx/ocean/oceancolor.shfx"
constexpr u32 kText_shaderfx_ocean_oceanwavedamp_shfx = 0xD197E0;   // "shaderfx/ocean/oceanwavedamp.shfx"
constexpr u32 kText_shaderfx_ocean_shore_shfx = 0xD197A4;   // "shaderfx/ocean/shore.shfx"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline float& g_E1894C = global<float>(0xE1894C);
inline float& g_E18954 = global<float>(0xE18954);
inline float& g_F89AF4 = global<float>(0xF89AF4);
inline float& g_F89AF8 = global<float>(0xF89AF8);
inline float& g_F89AFC = global<float>(0xF89AFC);
inline float& g_F89B00 = global<float>(0xF89B00);
inline float& g_F89B04 = global<float>(0xF89B04);
inline float& g_F89B08 = global<float>(0xF89B08);
inline float& g_F89B0C = global<float>(0xF89B0C);
inline float& g_F89B10 = global<float>(0xF89B10);
inline float& g_F89B14 = global<float>(0xF89B14);
inline float& g_F89B18 = global<float>(0xF89B18);
inline float& g_F89B1C = global<float>(0xF89B1C);
inline u8& g_F89B20 = global<u8>(0xF89B20);
inline Ref<Object_13>& g_F8D394 = global<Ref<Object_13>>(0xF8D394);
namespace exe {
inline Object_9* Effect_GetName(Word self) { return callVia<Object_9*>(k3_00B172D0, 0xB172D0, self); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloat2Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B00, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Material_SetShaderAndClearParameters(Word self, Word a1) { return callVia<s32>(k3_00B19210, 0xB19210, self, {a1}); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(0xB72B40, self); }
inline Object_7* MeshObject_GetElement(Word self, Word a1) { return call<Object_7*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return call<s32>(0xB74650, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 MapScene_SetupOceanMaterials(Word self, Word a1, Word a2) { return call<s32>(0x93D2D0, self, {a1, a2}); }
}
}
