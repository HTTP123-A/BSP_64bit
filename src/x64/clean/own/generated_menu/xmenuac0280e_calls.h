// xmenuac0280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuac0280e_types.h"

namespace game::xmenuac0280e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_FontRegistry = game::exe::var::rdata::fontRegistryVtable;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_ClockWise = game::exe::var::text::ClockWise;   // "ClockWise"
constexpr u32 kText_GuiCam = game::exe::var::text::GuiCam;   // "GuiCam_"
constexpr u32 kText_GuiDirectionalLight = game::exe::var::text::GuiDirectionalLight;   // "GuiDirectionalLight"
constexpr u32 kText_GuiLights = game::exe::var::text::GuiLights;   // "GuiLights"
constexpr u32 kText_Points = game::exe::var::text::Points;   // "Points"
constexpr u32 kText_RimWidthPercent = game::exe::var::text::RimWidthPercent;   // "RimWidthPercent"
constexpr u32 kText_StartAngle = game::exe::var::text::StartAngle;   // "StartAngle"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_TextureAngle = game::exe::var::text::TextureAngle;   // "TextureAngle"
constexpr u32 kText_TextureMode = game::exe::var::text::TextureMode;   // "TextureMode"
constexpr u32 kText_U0 = game::exe::var::rdata::rdata_D5C8A4;   // "U0"
constexpr u32 kText_U1 = game::exe::var::rdata::rdata_D5C8A0;   // "U1"
constexpr u32 kText_Value = game::exe::var::text::Value;   // "Value"
inline float& g_E13004 = global<float>(game::exe::var::data::data_E13004);
inline s32& g_F8BF44 = global<s32>(game::exe::var::data::registry);
namespace exe {
inline Object_20* GuiManager_FindCameraStore(Word self, Word a1) { return callVia<Object_20*>(k3_00AA3280, game::exe::fn::camera::BSP_GuiManager_FindCameraStore, self, {a1}); }
inline Object_20* GuiManager_CreateCameraStore(Word self, Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_00AA5070, game::exe::fn::camera::BSP_GuiManager_CreateCameraStore, self, {a1, a2, a3}); }
inline s32 GuiManager_RegisterPageByPriority(Word self, Word a1) { return callVia<s32>(k3_00AA52A0, game::exe::fn::hud::BSP_GuiManager_RegisterPageByPriority, self, {a1}); }
inline Object_8* GuiWidget_GetSize(Word self) { return callVia<Object_8*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiSection_SetTexture(Word self, Word a1) { return callVia<s32>(k3_00ABF6F0, game::exe::fn::render::BSP_GuiSection_SetTexture, self, {a1}); }
inline Object_15* FontRegistry_AllocateListSentinel_Provisional() { return callVia<Object_15*>(k3_00AC3400, game::exe::fn::hud::BSP_FontRegistry_AllocateListSentinel_Provisiona, 0); }
inline s32 FontRegistry_ReplacePath(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD51D0, game::exe::fn::hud::BSP_FontRegistry_ReplacePath, self, {a1, a2}); }
inline s32 Font_Destroy(Word self) { return callVia<s32>(k3_00AD53A0, game::exe::fn::hud::BSP_Font_Destroy, self); }
inline Object_29* Viewport_Construct(Word self) { return callVia<Object_29*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return callVia<Camera*>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline s32 Camera_SetSystemFogOwner(Word self, Word a1) { return callVia<s32>(k3_00B71940, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, self, {a1}); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline Node* Camera_Construct(Word self, Word a1) { return callVia<Node*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline s32 Scene_SetSceneResource(Word self, Word a1) { return callVia<s32>(k3_00B723F0, game::exe::fn::files::BSP_Scene_SetSceneResource, self, {a1}); }
inline Scene* NativeScene_Construct(Word self, Word a1) { return callVia<Scene*>(k3_00B724E0, game::exe::fn::other::BSP_NativeScene_Construct, self, {a1}); }
inline s32 AmbientLight_SetAmbient(Word self, Word a1) { return callVia<s32>(k3_00B7AF20, game::exe::fn::render::BSP_AmbientLight_SetAmbient, self, {a1}); }
inline s32 DirectionalLightPool_AllocateStaticSlot() { return callVia<s32>(k3_00B7BD40, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, 0); }
inline Light* DirectionalLight_Construct(Word self, Word a1) { return callVia<Light*>(k3_00B7C6B0, game::exe::fn::render::BSP_DirectionalLight_Construct, self, {a1}); }
inline Object_27* SceneResource_Construct(Word self, Word a1) { return callVia<Object_27*>(k3_00B83C50, game::exe::fn::files::BSP_SceneResource_Construct, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, game::exe::fn::ocean::fog68, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, game::exe::fn::ocean::fog78, self, {a1}); }
inline SystemFogOwner* SystemFogOwner_Construct(Word self) { return callVia<SystemFogOwner*>(k3_00B84E50, game::exe::fn::ocean::startFog, self); }
inline s32 Group_SetExplicitLocalSphere(Word self, Word a1) { return callVia<s32>(k3_00B8E6C0, game::exe::fn::other::BSP_Group_SetExplicitLocalSphere, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4222C0(Word self, Word a1) { return callVia<s32>(k3_004222C0, game::exe::fn::menu::cam4PairPush, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 Light_SetBaseDiffuse(Word self, Word a1) { return callVia<s32>(k3_004B62E0, game::exe::fn::effects::lightColour, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
}
}
