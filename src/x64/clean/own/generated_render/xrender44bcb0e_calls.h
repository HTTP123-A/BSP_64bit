// xrender44bcb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender44bcb0e_types.h"

namespace game::xrender44bcb0e {
constexpr u32 kText_AllLights = 0xCE76AC;   // "AllLights"
constexpr u32 kText_GGame_Render = 0xCE76EC;   // "GGame::Render"
constexpr u32 kText_TestDirectionalLight = 0xCE7694;   // "TestDirectionalLight"
inline s32& g_E08310 = global<s32>(0xE08310);
inline u8& g_E188AD = global<u8>(0xE188AD);
inline float& g_E18AE0 = global<float>(0xE18AE0);
inline float& g_E18AE4 = global<float>(0xE18AE4);
inline float& g_E18AE8 = global<float>(0xE18AE8);
inline float& g_E18AEC = global<float>(0xE18AEC);
inline u8& g_E18AF0 = global<u8>(0xE18AF0);
inline float& g_E18AF4 = global<float>(0xE18AF4);
inline float& g_E18AF8 = global<float>(0xE18AF8);
inline float& g_E18AFC = global<float>(0xE18AFC);
inline float& g_E18B00 = global<float>(0xE18B00);
inline u8& g_E18B04 = global<u8>(0xE18B04);
inline Object_9& g_E18B08 = global<Object_9>(0xE18B08);
inline u8& g_E18B18 = global<u8>(0xE18B18);
inline u8& g_E18B35 = global<u8>(0xE18B35);
inline s32& g_E18B38 = global<s32>(0xE18B38);
inline u8& g_E18B3C = global<u8>(0xE18B3C);
inline Ref<Object_27>& g_E198AC = global<Ref<Object_27>>(0xE198AC);
inline Ref<Object_21>& g_E198C4 = global<Ref<Object_21>>(0xE198C4);
inline Ref<NetworkPacketStatistics>& g_F871B4 = global<Ref<NetworkPacketStatistics>>(0xF871B4);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline Ref<Object_43>& g_F88C20 = global<Ref<Object_43>>(0xF88C20);
inline Ref<Object_20>& g_F8D394 = global<Ref<Object_20>>(0xF8D394);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
inline s32& g_109DB34 = global<s32>(0x109DB34);
namespace exe {
inline s32 function_A8AC00() { return call<s32>(0xA8AC00, 0); }
inline s32 ShadowMap_UpdateViewFromCamera(Word self, Word a1) { return call<s32>(0xA8F3B0, self, {a1}); }
inline s32 GuiManager_DrawLayers(Word self) { return call<s32>(0xAA45A0, self); }
inline s32 RenderService_FlushListener(Word self) { return call<s32>(0xB0D190, self); }
inline s32 RenderCommandQueue_GetRetentionControl(Word self) { return call<s32>(0xB1BF90, self); }
inline s32 RenderCommandQueue_Execute(Word self) { return call<s32>(0xB1EBE0, self); }
inline s32 RenderCommandQueue_DrawWorldLabels(Word self, Word a1) { return call<s32>(0xB1EF60, self, {a1}); }
inline SceneResource* Scene_GetLightingOwner(Word self) { return call<SceneResource*>(0xB72110, self); }
inline s32 Scene_SetSceneResource(Word self, Word a1) { return call<s32>(0xB723F0, self, {a1}); }
inline ShadowMap* Light_GetShadowMapOwner(Word self) { return call<ShadowMap*>(0xB7AAB0, self); }
inline s32 AmbientLight_SetAmbient(Word self, Word a1) { return callVia<s32>(k3_00B7AF20, 0xB7AF20, self, {a1}); }
inline s32 AmbientLight_SetMode3Ambient(Word self, Word a1) { return callVia<s32>(k3_00B7AF40, 0xB7AF40, self, {a1}); }
inline s32 AmbientLight_SetCubeFace(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B7AF60, 0xB7AF60, self, {a1, a2}); }
inline s32 Light_SetDiffuseScale(Word self, Word a1) { return call<s32>(0xB7AF90, self, {a1}); }
inline s32 Light_SetSpecularScale(Word self, Word a1) { return callVia<s32>(k3_00B7B010, 0xB7B010, self, {a1}); }
inline DirectionalLight* DirectionalLightPool_AllocateStaticSlot() { return call<DirectionalLight*>(0xB7BD40, 0); }
inline Lighting* AmbientLight_Construct(Word self) { return callVia<Lighting*>(k3_00B7C290, 0xB7C290, self); }
inline Light* DirectionalLight_Construct(Word self, Word a1) { return callVia<Light*>(k3_00B7C6B0, 0xB7C6B0, self, {a1}); }
inline s32 SceneResource_SetAmbientLight(Word self, Word a1) { return callVia<s32>(k3_00B825D0, 0xB825D0, self, {a1}); }
inline SceneResource* SceneResource_Construct(Word self, Word a1) { return callVia<SceneResource*>(k3_00B83C50, 0xB83C50, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Profiler_BeginCounter(Word self, Word a1) { return call<s32>(0xBE3640, self, {a1}); }
inline s32 Profiler_EndCounter(Word self, Word a1) { return call<s32>(0xBE3660, self, {a1}); }
inline s32 Profiler_DrawOverlay(Word self) { return call<s32>(0xBE3BF0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, 0x44BCB0, self, edx_); }
inline Vec3* Lighting_DirectionFromAngles(Word self, Word a1, Word a2) { return call<Vec3*>(0x4B4D80, self, {a1, a2}); }
inline s32 Light_SetBaseDiffuse(Word self, Word a1) { return call<s32>(0x4B62E0, self, {a1}); }
inline s32 Lighting_ApplyConfiguration(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4BACD0, self, edx_, {a1}); }
inline Object_25* InputManager_GetSingleton(Word self) { return call<Object_25*>(0x4BEC00, self); }
inline s32 Screenshot_BeginSequence() { return callVia<s32>(k3_004BFBF0, 0x4BFBF0, 0); }
inline s32 RenderWorldViewJob_GetSingleton(Word self) { return call<s32>(0x4C0960, self); }
inline s32 RenderCameraUpdateJob_GetSingleton(Word self) { return call<s32>(0x4C0A30, self); }
inline Object_23* FrameJobPool_GetSingleton(Word self) { return call<Object_23*>(0x4C1130, self); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 DiagnosticSink_GetOrCreate(Word self) { return callVia<s32>(k3_004C14C0, 0x4C14C0, self); }
inline Profiler* Profiler_GetInstance(Word self) { return call<Profiler*>(0x4C1DD0, self); }
inline s32 Screenshot_NextFramePath(Word self, Word ebx_) { return callWith<s32>(0x4C9A00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_36* NativeRenderResourceAliasNode_AllocateCopy(Word a1, Word a2, Word a3) { return call<Object_36*>(0x4CE6F0, 0, {a1, a2, a3}); }
inline s32 NativeAliasList_GrowCount(Word self, Word a1) { return call<s32>(0x4CE780, self, {a1}); }
inline s32 FrontEndPreview_Draw(Word self) { return call<s32>(0x503510, self); }
inline s32 InterfaceView_DrawTargetOrtho(Word self) { return call<s32>(0x535430, self); }
inline s32 InterfaceView_DrawGroundOrtho(Word self) { return call<s32>(0x59D7B0, self); }
inline s32 SoundFrame_ServiceInline() { return callVia<s32>(k3_00735B50, 0x735B50, 0); }
inline s32 NetworkPacketStatistics_FrameUpdate(Word self) { return call<s32>(0x78A430, self); }
}
}
