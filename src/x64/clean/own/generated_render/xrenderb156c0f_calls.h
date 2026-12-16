// xrenderb156c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb156c0f_types.h"

namespace game::xrenderb156c0f {
constexpr u32 kText_DRSH = 0xD5E500;   // "DRSH"
constexpr u32 kText_POST = 0xD5E4F0;   // "POST"
constexpr u32 kText_SCNE = 0xD5E4F8;   // "SCNE"
inline Ref<Object_38>& g_F8D394 = global<Ref<Object_38>>(0xF8D394);
inline s32& g_F8D39C = global<s32>(0xF8D39C);
inline u8& g_108D6DC = global<u8>(0x108D6DC);
inline Ref<Object_12>& g_1090AB0 = global<Ref<Object_12>>(0x1090AB0);
namespace exe {
inline s32 Gui_GetAspectExtent(Word self) { return call<s32>(0xAA1FE0, self); }
inline s32 CameraHistory_UpdateDelayedViewProjection(Word self, Word a1, Word a2) { return call<s32>(0xB0DB00, self, {a1, a2}); }
inline s32 Camera_ComputeFarCornerRays(Word a1, Word a2) { return call<s32>(0xB0EB10, 0, {a1, a2}); }
inline s32 RenderBatchPreparationJob_GetSingleton(Word self) { return call<s32>(0xB0FFB0, self); }
inline s32 SceneRenderer_DrawExcludedMotionBlurNode(Word self, Word a1, Word a2) { return call<s32>(0xB10500, self, {a1, a2}); }
inline s32 RenderDiagnostics_ResetCommandLabel(Word ebx_) { return callWith<s32>(0xB13510, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneRenderer_DrawStatsOverlay(Word self) { return call<s32>(0xB151E0, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline Camera* RenderCommand_GetCamera(Word self) { return call<Camera*>(0xB1BF40, self); }
inline s32 FrameTargets_SetSrgbWriteByte(Word self, Word a1) { return call<s32>(0xB1F700, self, {a1}); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return call<s32>(0xB1FAB0, self, {a1, a2}); }
inline s32 FrameTargets_SetDepthSurface(Word self, Word a1) { return callVia<s32>(k3_00B1FB00, 0xB1FB00, self, {a1}); }
inline bool CockpitHelper_IsNodeVisible(Word self) { return call<bool>(0xB3C550, self); }
inline s32 CockpitHelper_DrawCockpit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B3C6E0, 0xB3C6E0, self, {a1, a2}); }
inline s32 CockpitHelper_BeginFrame(Word self, Word a1, Word a2) { return call<s32>(0xB3C960, self, {a1, a2}); }
inline s32 D3D9Surface_StretchFrom(Word self, Word a1) { return call<s32>(0xB3CDA0, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegisters<s32>(0xB46A70, self, edx_); }
inline s32 PostEffectCapture_CopyIfEnabled(Word self) { return call<s32>(0xB4CAF0, self); }
inline Object_13* ShadowTextureHolder_GetTexture(Word self) { return call<Object_13*>(0xB4CB10, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return call<s32>(0xB4CB20, self); }
inline FrameTargets* PostEffectPass_GetRaw08(Word self) { return call<FrameTargets*>(0xB4CB90, self); }
inline Material* RenderChild_GetMaterial14(Word self) { return call<Material*>(0xB4CBA0, self); }
inline RenderTextureSurfaceOwner* NativeShadowMap_GetTextureHolder(Word self) { return call<RenderTextureSurfaceOwner*>(0xB4D170, self); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return call<s32>(0xB4DCC0, self, {a1}); }
inline s32 PostEffect20_AssignFrameTargetOwner(Word self, Word a1) { return call<s32>(0xB4E2B0, self, {a1}); }
inline ShadowTextureHolder* PostEffectPass_GetRaw18(Word self) { return call<ShadowTextureHolder*>(0xB4EC50, self); }
inline Object_26* PostEffectPass_GetExtent(Word self, Word a1) { return callVia<Object_26*>(k3_00B4ED30, 0xB4ED30, self, {a1}); }
inline s32 DistortionOwner_Render(Word self, Word a1) { return call<s32>(0xB4F1C0, self, {a1}); }
inline ShadowTextureHolder* PostEffectOwner_GetRaw23C(Word self) { return call<ShadowTextureHolder*>(0xB4FFE0, self); }
inline s32 LuminanceOwner_MeasureAndAdapt(Word self, Word a1) { return call<s32>(0xB50050, self, {a1}); }
inline s32 RenderBatch_GetCount(Word self) { return call<s32>(0xB51B20, self); }
inline s32 PostEffectState_RenderOldFilm(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB529A0, self, {a1, a2, a3, a4, a5}); }
inline s32 PostEffectPass_SetParamsAndDraw(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xB548C0, self, {a1, a2, a3, a4, a5, a6}); }
inline ShadowTextureHolder* BloomOwner_GetOutputHolder(Word self) { return call<ShadowTextureHolder*>(0xB54CD0, self); }
inline u32 Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegisters<u32>(0xB632D0, self, edx_); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return call<s32>(0xB6FBF0, self, {a1}); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline s32 Camera_GetField190(Word self, Word a1) { return callVia<s32>(k3_00B6FE60, 0xB6FE60, self, {a1}); }
inline s32 Camera_SetField194(Word self, Word a1) { return callVia<s32>(k3_00B6FE70, 0xB6FE70, self, {a1}); }
inline s32 Camera_SubmitViewToRenderer(Word self) { return call<s32>(0xB700A0, self); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, 0xB70490, self); }
inline Vec3* Camera_GetProjectedYAxis(Word self) { return call<Vec3*>(0xB70EA0, self); }
inline Vec3* Camera_GetProjectedXAxis(Word self) { return call<Vec3*>(0xB70FE0, self); }
inline s32 Camera_ExecuteFrameCommand(Word self) { return call<s32>(0xB71360, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Vector3f_Normalize(Word self, Word edx_) { return callRegisters<s32>(0x419510, self, edx_); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_18* FrameJobPool_GetSingleton(Word self) { return call<Object_18*>(0x4C1130, self); }
}
}
