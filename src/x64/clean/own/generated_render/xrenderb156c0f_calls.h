// xrenderb156c0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb156c0f_types.h"

namespace game::xrenderb156c0f {
constexpr u32 kText_DRSH = game::exe::var::text::DRSH;   // "DRSH"
constexpr u32 kText_POST = game::exe::var::text::POST;   // "POST"
constexpr u32 kText_SCNE = game::exe::var::text::SCNE;   // "SCNE"
inline Ref<Object_38>& g_F8D394 = global<Ref<Object_38>>(game::exe::var::mission::renderer);
inline s32& g_F8D39C = global<s32>(game::exe::var::ship::updateSubmarine);
inline u8& g_108D6DC = global<u8>(game::exe::var::render::guardFlag);
inline Ref<Object_12>& g_1090AB0 = global<Ref<Object_12>>(game::exe::var::timer);
namespace exe {
inline s32 Gui_GetAspectExtent(Word self) { return callVia<s32>(k3_00AA1FE0, game::exe::fn::render::shapeOf, self); }
inline s32 CameraHistory_UpdateDelayedViewProjection(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B0DB00, game::exe::fn::render::remember, self, {a1, a2}); }
inline s32 Camera_ComputeFarCornerRays(Word a1, Word a2) { return callVia<s32>(k3_00B0EB10, game::exe::fn::render::farCorners, 0, {a1, a2}); }
inline s32 RenderBatchPreparationJob_GetSingleton(Word self) { return callVia<s32>(k3_00B0FFB0, game::exe::fn::render::BSP_RenderBatchPreparationJob_GetSingleton, self); }
inline s32 SceneRenderer_DrawExcludedMotionBlurNode(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B10500, game::exe::fn::sceneRenderer::drawExcludedMotionBlurNode, self, {a1, a2}); }
inline s32 RenderDiagnostics_ResetCommandLabel(Word ebx_) { return callWith<s32>(game::exe::fn::renderDiagnostics::resetCommandLabel, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 SceneRenderer_DrawStatsOverlay(Word self) { return callVia<s32>(k3_00B151E0, game::exe::fn::render::drawNumbers, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline Camera* RenderCommand_GetCamera(Word self) { return callVia<Camera*>(k3_00B1BF40, game::exe::fn::render::BSP_RenderCommand_GetCamera, self); }
inline s32 FrameTargets_SetSrgbWriteByte(Word self, Word a1) { return callVia<s32>(k3_00B1F700, game::exe::fn::render::writesGamma, self, {a1}); }
inline s32 FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1FAB0, game::exe::fn::render::colourTarget, self, {a1, a2}); }
inline s32 FrameTargets_SetDepthSurface(Word self, Word a1) { return callVia<s32>(k3_00B1FB00, game::exe::fn::render::depthTarget, self, {a1}); }
inline bool CockpitHelper_IsNodeVisible(Word self) { return callVia<bool>(k3_00B3C550, game::exe::fn::other::BSP_CockpitHelper_IsNodeVisible, self); }
inline s32 CockpitHelper_DrawCockpit(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B3C6E0, game::exe::fn::render::drawCockpit, self, {a1, a2}); }
inline s32 CockpitHelper_BeginFrame(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B3C960, game::exe::fn::render::startCockpit, self, {a1, a2}); }
inline s32 D3D9Surface_StretchFrom(Word self, Word a1) { return callVia<s32>(k3_00B3CDA0, game::exe::fn::d3D9Surface::stretchFrom, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B46A70, game::exe::fn::shaderConstants::gatherAndUploadSystemPrefix, self, edx_); }
inline s32 PostEffectCapture_CopyIfEnabled(Word self) { return callVia<s32>(k3_00B4CAF0, game::exe::fn::other::BSP_PostEffectCapture_CopyIfEnabled, self); }
inline Object_13* ShadowTextureHolder_GetTexture(Word self) { return callVia<Object_13*>(k3_00B4CB10, game::exe::fn::render::BSP_ShadowTextureHolder_GetTexture, self); }
inline s32 RenderTextureSurfaceOwner_GetPrimarySurface(Word self) { return callVia<s32>(k3_00B4CB20, game::exe::fn::render::BSP_RenderTextureSurfaceOwner_GetPrimarySurface, self); }
inline FrameTargets* PostEffectPass_GetRaw08(Word self) { return callVia<FrameTargets*>(k3_00B4CB90, game::exe::fn::other::BSP_PostEffectPass_GetRaw08, self); }
inline Material* RenderChild_GetMaterial14(Word self) { return callVia<Material*>(k3_00B4CBA0, game::exe::fn::render::BSP_RenderChild_GetMaterial14, self); }
inline RenderTextureSurfaceOwner* NativeShadowMap_GetTextureHolder(Word self) { return callVia<RenderTextureSurfaceOwner*>(k3_00B4D170, game::exe::fn::render::BSP_NativeShadowMap_GetTextureHolder, self); }
inline s32 PostEffect_DrawFullscreenPrimitive(Word self, Word a1) { return callVia<s32>(k3_00B4DCC0, game::exe::fn::postEffect::drawFullscreenPrimitive, self, {a1}); }
inline s32 PostEffect20_AssignFrameTargetOwner(Word self, Word a1) { return callVia<s32>(k3_00B4E2B0, game::exe::fn::postEffect20::assignFrameTargetOwner, self, {a1}); }
inline ShadowTextureHolder* PostEffectPass_GetRaw18(Word self) { return callVia<ShadowTextureHolder*>(k3_00B4EC50, game::exe::fn::other::BSP_PostEffectPass_GetRaw18, self); }
inline Object_26* PostEffectPass_GetExtent(Word self, Word a1) { return callVia<Object_26*>(k3_00B4ED30, game::exe::fn::render::sizeOf, self, {a1}); }
inline s32 DistortionOwner_Render(Word self, Word a1) { return callVia<s32>(k3_00B4F1C0, game::exe::fn::render::bend, self, {a1}); }
inline ShadowTextureHolder* PostEffectOwner_GetRaw23C(Word self) { return callVia<ShadowTextureHolder*>(k3_00B4FFE0, game::exe::fn::other::BSP_PostEffectOwner_GetRaw23C, self); }
inline s32 LuminanceOwner_MeasureAndAdapt(Word self, Word a1) { return callVia<s32>(k3_00B50050, game::exe::fn::render::measure, self, {a1}); }
inline s32 RenderBatch_GetCount(Word self) { return callVia<s32>(k3_00B51B20, game::exe::fn::render::BSP_RenderBatch_GetCount, self); }
inline s32 PostEffectState_RenderOldFilm(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B529A0, game::exe::fn::render::oldFilm, self, {a1, a2, a3, a4, a5}); }
inline s32 PostEffectPass_SetParamsAndDraw(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B548C0, game::exe::fn::render::shine, self, {a1, a2, a3, a4, a5, a6}); }
inline ShadowTextureHolder* BloomOwner_GetOutputHolder(Word self) { return callVia<ShadowTextureHolder*>(k3_00B54CD0, game::exe::fn::other::BSP_BloomOwner_GetOutputHolder, self); }
inline u32 Matrix4f_InvertGeneral(Word self, Word edx_) { return callRegistersVia<u32>(k3_00B632D0, game::exe::fn::cameraInput::inverse, self, edx_); }
inline s32 Camera_SetNearPlane(Word self, Word a1) { return callVia<s32>(k3_00B6FBF0, game::exe::fn::camera::setValue1D4, self, {a1}); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline s32 Camera_GetField190(Word self, Word a1) { return callVia<s32>(k3_00B6FE60, game::exe::fn::camera::BSP_Camera_GetField190, self, {a1}); }
inline s32 Camera_SetField194(Word self, Word a1) { return callVia<s32>(k3_00B6FE70, game::exe::fn::camera::BSP_Camera_SetField194, self, {a1}); }
inline s32 Camera_SubmitViewToRenderer(Word self) { return callVia<s32>(k3_00B700A0, game::exe::fn::camera::submitViewToRenderer, self); }
inline s32 Camera_GetViewProjectionMatrix(Word self) { return callVia<s32>(k3_00B70490, game::exe::fn::planes::viewOfCamera, self); }
inline Vec3* Camera_GetProjectedYAxis(Word self) { return callVia<Vec3*>(k3_00B70EA0, game::exe::fn::render::up, self); }
inline Vec3* Camera_GetProjectedXAxis(Word self) { return callVia<Vec3*>(k3_00B70FE0, game::exe::fn::effects::rightOfCamera, self); }
inline s32 Camera_ExecuteFrameCommand(Word self) { return callVia<s32>(k3_00B71360, game::exe::fn::camera::executeFrameCommand, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<s32>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_18* FrameJobPool_GetSingleton(Word self) { return callVia<Object_18*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
}
}
