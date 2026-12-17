// xrender4d2660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4d2660e_types.h"

namespace game::xrender4d2660e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Ambient = game::exe::var::text::Ambient;   // "Ambient"
constexpr u32 kText_AmbientCube = game::exe::var::text::AmbientCube;   // "AmbientCube"
constexpr u32 kText_AmbientLumOffset = game::exe::var::text::AmbientLumOffset;   // "AmbientLumOffset"
constexpr u32 kText_AmbientLumScale = game::exe::var::text::AmbientLumScale;   // "AmbientLumScale"
constexpr u32 kText_Angles = game::exe::var::text::Angles;   // "Angles"
constexpr u32 kText_Back = game::exe::var::text::Back;   // "Back"
constexpr u32 kText_Bottom = game::exe::var::text::Bottom;   // "Bottom"
constexpr u32 kText_BushDiffuseFactor = game::exe::var::text::BushDiffuseFactor;   // "BushDiffuseFactor"
constexpr u32 kText_BushNormalAllowed = game::exe::var::text::BushNormalAllowed;   // "BushNormalAllowed"
constexpr u32 kText_BushShadowAllowed = game::exe::var::text::BushShadowAllowed;   // "BushShadowAllowed"
constexpr u32 kText_BushTextureName = game::exe::var::text::BushTextureName;   // "BushTextureName"
constexpr u32 kText_CloudShadowMap = game::exe::var::text::CloudShadowMap;   // "CloudShadowMap"
constexpr u32 kText_Color = game::exe::var::text::Color;   // "Color"
constexpr u32 kText_DiffAtlas_A = game::exe::var::text::DiffAtlas_A;   // "DiffAtlas_A"
constexpr u32 kText_DiffAtlas_B = game::exe::var::text::DiffAtlas_B;   // "DiffAtlas_B"
constexpr u32 kText_Diffuse = game::exe::var::text::Diffuse;   // "Diffuse"
constexpr u32 kText_Files = game::exe::var::text::Files;   // "Files"
constexpr u32 kText_Front = game::exe::var::text::Front;   // "Front"
constexpr u32 kText_HDR = game::exe::var::text::HDR_CE90B4;   // "HDR"
constexpr u32 kText_HDR_ = game::exe::var::text::HDR;   // "HDR_"
constexpr u32 kText_HorizontalAngle = game::exe::var::text::HorizontalAngle;   // "HorizontalAngle"
constexpr u32 kText_Left = game::exe::var::text::Left;   // "Left"
constexpr u32 kText_Lights = game::exe::var::text::Lights;   // "Lights"
constexpr u32 kText_Luminance = game::exe::var::text::Luminance;   // "Luminance"
constexpr u32 kText_MaskTexture = game::exe::var::text::MaskTexture;   // "MaskTexture"
constexpr u32 kText_NoiseTexture = game::exe::var::text::NoiseTexture;   // "NoiseTexture"
constexpr u32 kText_NormAtlas = game::exe::var::text::NormAtlas;   // "NormAtlas"
constexpr u32 kText_NumParticles = game::exe::var::text::NumParticles;   // "NumParticles"
constexpr u32 kText_ParticleMultiplier = game::exe::var::text::ParticleMultiplier;   // "ParticleMultiplier"
constexpr u32 kText_ReflCubemap = game::exe::var::text::ReflCubemap;   // "ReflCubemap"
constexpr u32 kText_ReflectionCubeMap = game::exe::var::text::ReflectionCubeMap;   // "ReflectionCubeMap"
constexpr u32 kText_Right = game::exe::var::text::Right;   // "Right"
constexpr u32 kText_Skybox = game::exe::var::text::Skybox;   // "Skybox"
constexpr u32 kText_SkyboxLuminance = game::exe::var::text::SkyboxLuminance;   // "SkyboxLuminance"
constexpr u32 kText_SkyboxRotate = game::exe::var::text::SkyboxRotate;   // "SkyboxRotate"
constexpr u32 kText_Specular = game::exe::var::text::Specular;   // "Specular"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
constexpr u32 kText_StaticShadowTexture = game::exe::var::text::StaticShadowTexture;   // "StaticShadowTexture"
constexpr u32 kText_Sun = game::exe::var::text::Sun;   // "Sun"
constexpr u32 kText_TerrainLUT = game::exe::var::text::TerrainLUT;   // "TerrainLUT"
constexpr u32 kText_Tex00 = game::exe::var::text::Tex00;   // "Tex00"
constexpr u32 kText_Tex01 = game::exe::var::text::Tex01;   // "Tex01"
constexpr u32 kText_Tex02 = game::exe::var::text::Tex02;   // "Tex02"
constexpr u32 kText_Tex03 = game::exe::var::text::Tex03;   // "Tex03"
constexpr u32 kText_Tex04 = game::exe::var::text::Tex04;   // "Tex04"
constexpr u32 kText_Tex05 = game::exe::var::text::Tex05;   // "Tex05"
constexpr u32 kText_Tex06 = game::exe::var::text::Tex06;   // "Tex06"
constexpr u32 kText_Tex07 = game::exe::var::text::Tex07;   // "Tex07"
constexpr u32 kText_Tex08 = game::exe::var::text::Tex08;   // "Tex08"
constexpr u32 kText_Tex09 = game::exe::var::text::Tex09;   // "Tex09"
constexpr u32 kText_Tex10 = game::exe::var::text::Tex10;   // "Tex10"
constexpr u32 kText_Tex11 = game::exe::var::text::Tex11;   // "Tex11"
constexpr u32 kText_Tex12 = game::exe::var::text::Tex12;   // "Tex12"
constexpr u32 kText_Tex13 = game::exe::var::text::Tex13;   // "Tex13"
constexpr u32 kText_Tex14 = game::exe::var::text::Tex14;   // "Tex14"
constexpr u32 kText_Tex15 = game::exe::var::text::Tex15;   // "Tex15"
constexpr u32 kText_TextureFile = game::exe::var::text::TextureFile;   // "TextureFile"
constexpr u32 kText_ThunderStorm = game::exe::var::text::ThunderStorm;   // "ThunderStorm"
constexpr u32 kText_Top = game::exe::var::text::Top;   // "Top"
constexpr u32 kText_UWAmbient = game::exe::var::text::UWAmbient;   // "UWAmbient"
constexpr u32 kText_UWDiffuse = game::exe::var::text::UWDiffuse;   // "UWDiffuse"
constexpr u32 kText_VerticalAngle = game::exe::var::text::VerticalAngle;   // "VerticalAngle"
constexpr u32 kText_WaterTracerColor = game::exe::var::text::WaterTracerColor;   // "WaterTracerColor"
constexpr u32 kText_dds = game::exe::var::text::dds;   // ".dds"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_newname = game::exe::var::text::newname;   // "newname"
constexpr u32 kText_ocean = game::exe::var::text::ocean;   // "_ocean"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F876A4 = global<s32>(game::exe::var::gameTime);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline Ref<SoundSystem>& g_F8BBD8 = global<Ref<SoundSystem>>(game::exe::var::mission::sounds);
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(game::exe::var::hotScene::detailOptions);
inline Ref<Object_61>& g_F8D394 = global<Ref<Object_61>>(game::exe::var::mission::renderer);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(game::exe::var::ship::updateSubmarine);
inline Ref<WorldParameterTable>& g_F8D434 = global<Ref<WorldParameterTable>>(game::exe::var::data::data_F8D434);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SoundSystem_SetRetainedChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A7F2F0, game::exe::fn::sound::BSP_SoundSystem_SetRetainedChannel, self, {a1, a2}); }
inline Ref<Object_20>* SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<Ref<Object_20>*>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 DirectionalShadowOwner_RenderGroundOrthoView(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::render::BSP_DirectionalShadowOwner_RenderGroundOrthoView, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 Camera_SetGuiOrthoProjection(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00AA2020, game::exe::fn::camera::BSP_Camera_SetGuiOrthoProjection, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 FoliageSystem_SetBushNormalAllowed(Word self, Word a1) { return callVia<s32>(k3_00AD5730, game::exe::fn::ocean::BSP_FoliageSystem_SetBushNormalAllowed, self, {a1}); }
inline s32 FoliageSystem_RefreshBushTextures(Word self) { return callVia<s32>(k3_00AD60D0, game::exe::fn::render::BSP_FoliageSystem_RefreshBushTextures, self); }
inline s32 FoliageSystem_SetBushDiffuseFactor(Word self, Word a1) { return callVia<s32>(k3_00AD7140, game::exe::fn::ocean::BSP_FoliageSystem_SetBushDiffuseFactor, self, {a1}); }
inline s32 FoliageSystem_SetBushTextureName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD7FE0, game::exe::fn::render::BSP_FoliageSystem_SetBushTextureName, self, {a1, a2}); }
inline s32 SceneRenderer_SubmitSceneRender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B101C0, game::exe::fn::render::BSP_SceneRenderer_SubmitSceneRender, self, {a1, a2}); }
inline s32 WorldParameterTable_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1B830, game::exe::fn::other::BSP_WorldParameterTable_SetString, self, {a1, a2}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<char*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline Object_42* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Object_42*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<Geometry*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 NativeGeneratedModel_Render(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B748E0, game::exe::fn::hotScene::drawMeshNode, self, {a1, a2, a3, a4}); }
inline DirectionalShadowOwner* Light_GetShadowMapOwner(Word self) { return callVia<DirectionalShadowOwner*>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* VFS_AddAlias(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BDF590, game::exe::fn::files::BSP_VFS_AddAlias, self, {a1, a2}); }
inline s32 VFS_ClearAliases(Word self) { return callVia<s32>(k3_00BDF940, game::exe::fn::files::BSP_VFS_ClearAliases, self); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline Object_26* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_26*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return callVia<s32>(k3_0042B260, game::exe::fn::math::normalize, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline SceneProperty* ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<SceneProperty*>(k3_004772C0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, self, {a1}); }
inline Object_15* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_15*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 LightingConfiguration_ConstructDefault(Word self) { return callVia<s32>(k3_004B6800, game::exe::fn::render::BSP_LightingConfiguration_ConstructDefault, self); }
inline Object_3* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_3*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, game::exe::fn::hud::BSP_Game_TogglePauseMenu, self); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, self); }
inline s32 SceneRecord_LoadCloudAreas(Word self, Word edx_) { return callRegistersVia<s32>(k3_004E7220, game::exe::fn::ocean::BSP_SceneRecord_LoadCloudAreas, self, edx_); }
inline s32 SceneRecord_ReadSunLightProperties(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_SceneRecord_ReadSunLightProperties, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline s32 FishSchoolModel_UpdateCameraFade(Word self, Word a1) { return callVia<s32>(k3_00707B00, game::exe::fn::models::BSP_FishSchoolModel_UpdateCameraFade, self, {a1}); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, game::exe::fn::models::BSP_NativeNode_SetHierarchyMask, self, {a1}); }
inline s32 Session_RequestPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771F20, game::exe::fn::render::BSP_Session_RequestPlayerSurrender, self, {a1, a2}); }
inline s32 Environment_ApplyToCamera(Word self, Word a1, Word a2) { return callVia<s32>(k3_0078CFF0, game::exe::fn::camera::BSP_Environment_ApplyToCamera, self, {a1, a2}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 Simple3dScene_SubmitRender(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::render::BSP_Simple3dScene_SubmitRender, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
