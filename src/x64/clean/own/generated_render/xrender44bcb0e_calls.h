// xrender44bcb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender44bcb0e_types.h"

namespace game::xrender44bcb0e {
constexpr u32 kText_AllLights = game::exe::var::text::AllLights;   // "AllLights"
constexpr u32 kText_GGame_Render = game::exe::var::text::GGame_Render;   // "GGame::Render"
constexpr u32 kText_TestDirectionalLight = game::exe::var::text::TestDirectionalLight;   // "TestDirectionalLight"
inline s32& g_E08310 = global<s32>(game::exe::var::data::activePriority);
inline u8& g_E188AD = global<u8>(game::exe::var::data::data_E188AD);
inline float& g_E18AE0 = global<float>(game::exe::var::data::data_E18AE0);
inline float& g_E18AE4 = global<float>(game::exe::var::data::data_E18AE4);
inline float& g_E18AE8 = global<float>(game::exe::var::data::data_E18AE8);
inline float& g_E18AEC = global<float>(game::exe::var::data::data_E18AEC);
inline u8& g_E18AF0 = global<u8>(game::exe::var::data::data_E18AF0);
inline float& g_E18AF4 = global<float>(game::exe::var::data::data_E18AF4);
inline float& g_E18AF8 = global<float>(game::exe::var::data::data_E18AF8);
inline float& g_E18AFC = global<float>(game::exe::var::data::data_E18AFC);
inline float& g_E18B00 = global<float>(game::exe::var::data::data_E18B00);
inline u8& g_E18B04 = global<u8>(game::exe::var::data::data_E18B04);
inline Object_9& g_E18B08 = global<Object_9>(game::exe::var::data::data_E18B08);
inline u8& g_E18B18 = global<u8>(game::exe::var::data::data_E18B18);
inline u8& g_E18B35 = global<u8>(game::exe::var::data::data_E18B35);
inline s32& g_E18B38 = global<s32>(game::exe::var::data::data_E18B38);
inline u8& g_E18B3C = global<u8>(game::exe::var::data::data_E18B3C);
inline Ref<Object_27>& g_E198AC = global<Ref<Object_27>>(game::exe::var::menus::main);
inline Ref<Object_21>& g_E198C4 = global<Ref<Object_21>>(game::exe::var::view);
inline Ref<NetworkPacketStatistics>& g_F871B4 = global<Ref<NetworkPacketStatistics>>(game::exe::var::data::data_F871B4);
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline Ref<Object_43>& g_F88C20 = global<Ref<Object_43>>(game::exe::var::data::data_F88C20);
inline Ref<Object_20>& g_F8D394 = global<Ref<Object_20>>(game::exe::var::mission::renderer);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
inline s32& g_109DB34 = global<s32>(game::exe::var::data::data_109DB34);
namespace exe {
inline s32 function_A8AC00() { return callVia<s32>(k3_00A8AC00, game::exe::fn::render::fn_A8AC00, 0); }
inline s32 ShadowMap_UpdateViewFromCamera(Word self, Word a1) { return callVia<s32>(k3_00A8F3B0, game::exe::fn::render::BSP_ShadowMap_UpdateViewFromCamera, self, {a1}); }
inline s32 GuiManager_DrawLayers(Word self) { return callVia<s32>(k3_00AA45A0, game::exe::fn::render::BSP_GuiManager_DrawLayers, self); }
inline s32 RenderService_FlushListener(Word self) { return callVia<s32>(k3_00B0D190, game::exe::fn::render::BSP_RenderService_FlushListener, self); }
inline s32 RenderCommandQueue_GetRetentionControl(Word self) { return callVia<s32>(k3_00B1BF90, game::exe::fn::render::BSP_RenderCommandQueue_GetRetentionControl, self); }
inline s32 RenderCommandQueue_Execute(Word self) { return callVia<s32>(k3_00B1EBE0, game::exe::fn::render::drawQueue, self); }
inline s32 RenderCommandQueue_DrawWorldLabels(Word self, Word a1) { return callVia<s32>(k3_00B1EF60, game::exe::fn::render::BSP_RenderCommandQueue_DrawWorldLabels, self, {a1}); }
inline SceneResource* Scene_GetLightingOwner(Word self) { return callVia<SceneResource*>(k3_00B72110, game::exe::fn::render::BSP_Scene_GetLightingOwner, self); }
inline s32 Scene_SetSceneResource(Word self, Word a1) { return callVia<s32>(k3_00B723F0, game::exe::fn::files::BSP_Scene_SetSceneResource, self, {a1}); }
inline ShadowMap* Light_GetShadowMapOwner(Word self) { return callVia<ShadowMap*>(k3_00B7AAB0, game::exe::fn::render::BSP_Light_GetShadowMapOwner, self); }
inline s32 AmbientLight_SetAmbient(Word self, Word a1) { return callVia<s32>(k3_00B7AF20, game::exe::fn::render::BSP_AmbientLight_SetAmbient, self, {a1}); }
inline s32 AmbientLight_SetMode3Ambient(Word self, Word a1) { return callVia<s32>(k3_00B7AF40, game::exe::fn::render::BSP_AmbientLight_SetMode3Ambient, self, {a1}); }
inline s32 AmbientLight_SetCubeFace(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B7AF60, game::exe::fn::render::BSP_AmbientLight_SetCubeFace, self, {a1, a2}); }
inline s32 Light_SetDiffuseScale(Word self, Word a1) { return callVia<s32>(k3_00B7AF90, game::exe::fn::effects::lightScale, self, {a1}); }
inline s32 Light_SetSpecularScale(Word self, Word a1) { return callVia<s32>(k3_00B7B010, game::exe::fn::render::BSP_Light_SetSpecularScale, self, {a1}); }
inline DirectionalLight* DirectionalLightPool_AllocateStaticSlot() { return callVia<DirectionalLight*>(k3_00B7BD40, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, 0); }
inline Lighting* AmbientLight_Construct(Word self) { return callVia<Lighting*>(k3_00B7C290, game::exe::fn::render::BSP_AmbientLight_Construct, self); }
inline Light* DirectionalLight_Construct(Word self, Word a1) { return callVia<Light*>(k3_00B7C6B0, game::exe::fn::render::BSP_DirectionalLight_Construct, self, {a1}); }
inline s32 SceneResource_SetAmbientLight(Word self, Word a1) { return callVia<s32>(k3_00B825D0, game::exe::fn::render::BSP_SceneResource_SetAmbientLight, self, {a1}); }
inline SceneResource* SceneResource_Construct(Word self, Word a1) { return callVia<SceneResource*>(k3_00B83C50, game::exe::fn::files::BSP_SceneResource_Construct, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Profiler_BeginCounter(Word self, Word a1) { return callVia<s32>(k3_00BE3640, game::exe::fn::other::BSP_Profiler_BeginCounter, self, {a1}); }
inline s32 Profiler_EndCounter(Word self, Word a1) { return callVia<s32>(k3_00BE3660, game::exe::fn::other::BSP_Profiler_EndCounter, self, {a1}); }
inline s32 Profiler_DrawOverlay(Word self) { return callVia<s32>(k3_00BE3BF0, game::exe::fn::render::BSP_Profiler_DrawOverlay, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, game::exe::fn::other::BSP_NativeString_ConstructCopy, self, edx_); }
inline Vec3* Lighting_DirectionFromAngles(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_004B4D80, game::exe::fn::math::direction, self, {a1, a2}); }
inline s32 Light_SetBaseDiffuse(Word self, Word a1) { return callVia<s32>(k3_004B62E0, game::exe::fn::effects::lightColour, self, {a1}); }
inline s32 Lighting_ApplyConfiguration(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004BACD0, game::exe::fn::render::BSP_Lighting_ApplyConfiguration, self, edx_, {a1}); }
inline Object_25* InputManager_GetSingleton(Word self) { return callVia<Object_25*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 Screenshot_BeginSequence() { return callVia<s32>(k3_004BFBF0, game::exe::fn::other::BSP_Screenshot_BeginSequence, 0); }
inline s32 RenderWorldViewJob_GetSingleton(Word self) { return callVia<s32>(k3_004C0960, game::exe::fn::render::BSP_RenderWorldViewJob_GetSingleton, self); }
inline s32 RenderCameraUpdateJob_GetSingleton(Word self) { return callVia<s32>(k3_004C0A30, game::exe::fn::render::BSP_RenderCameraUpdateJob_GetSingleton, self); }
inline Object_23* FrameJobPool_GetSingleton(Word self) { return callVia<Object_23*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, game::exe::fn::ships::BSP_DiagnosticSink_GetOrCreate, self); }
inline Profiler* Profiler_GetInstance(Word self) { return callVia<Profiler*>(k3_004C1DD0, game::exe::fn::other::BSP_Profiler_GetInstance, self); }
inline s32 Screenshot_NextFramePath(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::app::BSP_Screenshot_NextFramePath, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_36* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return callVia<Object_36*>(k3_004CE6F0, game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CE780, game::exe::fn::other::BSP_NativeAliasList_GrowCount, self, {a1}); }
inline s32 FrontEndPreview_Draw(Word self) { return callVia<s32>(k3_00503510, game::exe::fn::render::BSP_FrontEndPreview_Draw, self); }
inline s32 InterfaceView_DrawTargetOrtho(Word self) { return callVia<s32>(k3_00535430, game::exe::fn::render::BSP_InterfaceView_DrawTargetOrtho, self); }
inline s32 InterfaceView_DrawGroundOrtho(Word self) { return callVia<s32>(k3_0059D7B0, game::exe::fn::render::BSP_InterfaceView_DrawGroundOrtho, self); }
inline s32 SoundFrame_ServiceInline() { return callVia<s32>(k3_00735B50, game::exe::fn::sound::BSP_SoundFrame_ServiceInline, 0); }
inline s32 NetworkPacketStatistics_FrameUpdate(Word self) { return callVia<s32>(k3_0078A430, game::exe::fn::network::BSP_NetworkPacketStatistics_FrameUpdate, self); }
}
}
