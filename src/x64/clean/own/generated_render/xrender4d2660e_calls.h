// xrender4d2660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4d2660e_types.h"

namespace game::xrender4d2660e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_Ambient = 0xCE60DC;   // "Ambient"
constexpr u32 kText_AmbientCube = 0xCE92EC;   // "AmbientCube"
constexpr u32 kText_AmbientLumOffset = 0xCE9340;   // "AmbientLumOffset"
constexpr u32 kText_AmbientLumScale = 0xCE9354;   // "AmbientLumScale"
constexpr u32 kText_Angles = 0xCE92A0;   // "Angles"
constexpr u32 kText_Back = 0xCE92C0;   // "Back"
constexpr u32 kText_Bottom = 0xCE92D0;   // "Bottom"
constexpr u32 kText_BushDiffuseFactor = 0xCE932C;   // "BushDiffuseFactor"
constexpr u32 kText_BushNormalAllowed = 0xCE9308;   // "BushNormalAllowed"
constexpr u32 kText_BushShadowAllowed = 0xCE9364;   // "BushShadowAllowed"
constexpr u32 kText_BushTextureName = 0xCE931C;   // "BushTextureName"
constexpr u32 kText_CloudShadowMap = 0xCE9B88;   // "CloudShadowMap"
constexpr u32 kText_Color = 0xCE93F8;   // "Color"
constexpr u32 kText_DiffAtlas_A = 0xCE9B7C;   // "DiffAtlas_A"
constexpr u32 kText_DiffAtlas_B = 0xCE9B70;   // "DiffAtlas_B"
constexpr u32 kText_Diffuse = 0xCE60D4;   // "Diffuse"
constexpr u32 kText_Files = 0xCE9B30;   // "Files"
constexpr u32 kText_Front = 0xCE92C8;   // "Front"
constexpr u32 kText_HDR = 0xCE90B4;   // "HDR"
constexpr u32 kText_HDR_ = 0xCE9BFC;   // "HDR_"
constexpr u32 kText_HorizontalAngle = 0xCE9290;   // "HorizontalAngle"
constexpr u32 kText_Left = 0xCE92E4;   // "Left"
constexpr u32 kText_Lights = 0xCE9C0C;   // "Lights"
constexpr u32 kText_Luminance = 0xCE92B4;   // "Luminance"
constexpr u32 kText_MaskTexture = 0xCE9B58;   // "MaskTexture"
constexpr u32 kText_NoiseTexture = 0xCE94FC;   // "NoiseTexture"
constexpr u32 kText_NormAtlas = 0xCE9B64;   // "NormAtlas"
constexpr u32 kText_NumParticles = 0xCE940C;   // "NumParticles"
constexpr u32 kText_ParticleMultiplier = 0xCE5FD8;   // "ParticleMultiplier"
constexpr u32 kText_ReflCubemap = 0xCE9BD0;   // "ReflCubemap"
constexpr u32 kText_ReflectionCubeMap = 0xCE9B98;   // "ReflectionCubeMap"
constexpr u32 kText_Right = 0xCE92DC;   // "Right"
constexpr u32 kText_Skybox = 0xCE9C04;   // "Skybox"
constexpr u32 kText_SkyboxLuminance = 0xCE9BDC;   // "SkyboxLuminance"
constexpr u32 kText_SkyboxRotate = 0xCE9BEC;   // "SkyboxRotate"
constexpr u32 kText_Specular = 0xCE60C8;   // "Specular"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
constexpr u32 kText_StaticShadowTexture = 0xCE9B38;   // "StaticShadowTexture"
constexpr u32 kText_Sun = 0xCE98F0;   // "Sun"
constexpr u32 kText_TerrainLUT = 0xCE9B4C;   // "TerrainLUT"
constexpr u32 kText_Tex00 = 0xCE93F0;   // "Tex00"
constexpr u32 kText_Tex01 = 0xCE93E8;   // "Tex01"
constexpr u32 kText_Tex02 = 0xCE93E0;   // "Tex02"
constexpr u32 kText_Tex03 = 0xCE93D8;   // "Tex03"
constexpr u32 kText_Tex04 = 0xCE93D0;   // "Tex04"
constexpr u32 kText_Tex05 = 0xCE93C8;   // "Tex05"
constexpr u32 kText_Tex06 = 0xCE93C0;   // "Tex06"
constexpr u32 kText_Tex07 = 0xCE93B8;   // "Tex07"
constexpr u32 kText_Tex08 = 0xCE93B0;   // "Tex08"
constexpr u32 kText_Tex09 = 0xCE93A8;   // "Tex09"
constexpr u32 kText_Tex10 = 0xCE93A0;   // "Tex10"
constexpr u32 kText_Tex11 = 0xCE9398;   // "Tex11"
constexpr u32 kText_Tex12 = 0xCE9390;   // "Tex12"
constexpr u32 kText_Tex13 = 0xCE9388;   // "Tex13"
constexpr u32 kText_Tex14 = 0xCE9380;   // "Tex14"
constexpr u32 kText_Tex15 = 0xCE9378;   // "Tex15"
constexpr u32 kText_TextureFile = 0xCE9400;   // "TextureFile"
constexpr u32 kText_ThunderStorm = 0xCE9BB0;   // "ThunderStorm"
constexpr u32 kText_Top = 0xCE92D8;   // "Top"
constexpr u32 kText_UWAmbient = 0xCE92F8;   // "UWAmbient"
constexpr u32 kText_UWDiffuse = 0xCE92A8;   // "UWDiffuse"
constexpr u32 kText_VerticalAngle = 0xCE9280;   // "VerticalAngle"
constexpr u32 kText_WaterTracerColor = 0xCE7D64;   // "WaterTracerColor"
constexpr u32 kText_dds = 0xCE9BC8;   // ".dds"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_newname = 0xCE9B28;   // "newname"
constexpr u32 kText_ocean = 0xCE9BC0;   // "_ocean"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F876A4 = global<s32>(0xF876A4);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(0xF8BBD8);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
inline Ref<Object_61>& g_F8D394 = global<Ref<Object_61>>(0xF8D394);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(0xF8D39C);
inline Ref<WorldParameterTable>& g_F8D434 = global<Ref<WorldParameterTable>>(0xF8D434);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 SoundSystem_SetRetainedChannel(Word self, Word a1, Word a2) { return call<s32>(0xA7F2F0, self, {a1, a2}); }
inline Ref<Object_20>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<Ref<Object_20>*>(0xA83FD0, self, {a1, a2}); }
inline s32 DirectionalShadowOwner_RenderGroundOrthoView(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xA8E860, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 Camera_SetGuiOrthoProjection(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xAA2020, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 FoliageSystem_SetBushNormalAllowed(Word self, Word a1) { return callVia<s32>(k3_00AD5730, 0xAD5730, self, {a1}); }
inline s32 FoliageSystem_RefreshBushTextures(Word self) { return call<s32>(0xAD60D0, self); }
inline s32 FoliageSystem_SetBushDiffuseFactor(Word self, Word a1) { return call<s32>(0xAD7140, self, {a1}); }
inline s32 FoliageSystem_SetBushTextureName(Word self, Word a1, Word a2) { return call<s32>(0xAD7FE0, self, {a1, a2}); }
inline s32 SceneRenderer_SubmitSceneRender(Word self, Word a1, Word a2) { return call<s32>(0xB101C0, self, {a1, a2}); }
inline s32 WorldParameterTable_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1B830, 0xB1B830, self, {a1, a2}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<char*>(0xB67720, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<char*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline Object_42* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_42*>(0xB73260, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB748E0, self, {a1, a2, a3, a4}); }
inline DirectionalShadowOwner* Light_GetShadowMapOwner(Word self) { return call<DirectionalShadowOwner*>(0xB7AAB0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* VFS_AddAlias(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BDF590, 0xBDF590, self, {a1, a2}); }
inline s32 VFS_ClearAliases(Word self) { return callVia<s32>(k3_00BDF940, 0xBDF940, self); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_26* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_26*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(0x42B260, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline SceneProperty* ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<SceneProperty*>(k3_004772C0, 0x4772C0, self, {a1}); }
inline Object_15* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_15*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 LightingConfiguration_ConstructDefault(Word self) { return call<s32>(0x4B6800, self); }
inline Object_3* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_3*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, 0x4DB030, self); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, 0x4E5C00, self); }
inline s32 SceneRecord_LoadCloudAreas(Word self, Word edx_) { return callRegisters<s32>(0x4E7220, self, edx_); }
inline s32 SceneRecord_ReadSunLightProperties(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x4EA870, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4F9B30, self, edx_, {a1}); }
inline s32 FishSchoolModel_UpdateCameraFade(Word self, Word a1) { return call<s32>(0x707B00, self, {a1}); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, 0x7099C0, self, {a1}); }
inline s32 Session_RequestPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771F20, 0x771F20, self, {a1, a2}); }
inline s32 Environment_ApplyToCamera(Word self, Word a1, Word a2) { return call<s32>(0x78CFF0, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 Simple3dScene_SubmitRender(Word self, Word ebx_) { return callWith<s32>(0x93D250, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
