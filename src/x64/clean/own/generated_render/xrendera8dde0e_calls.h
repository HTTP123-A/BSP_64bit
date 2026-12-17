// xrendera8dde0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrendera8dde0e_types.h"

namespace game::xrendera8dde0e {
constexpr u32 kTable_DirectionalShadowOwner = game::exe::var::rdata::rdata_D5B574;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_ShadowDepthTarget = game::exe::var::rdata::rdata_D5B5E8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_SHBU = game::exe::var::text::SHBU;   // "SHBU"
constexpr u32 kText_ShadowBufferCamera0 = game::exe::var::text::ShadowBufferCamera0;   // "ShadowBufferCamera0"
constexpr u32 kText_ShadowBufferCamera1 = game::exe::var::text::ShadowBufferCamera1;   // "ShadowBufferCamera1"
constexpr u32 kText_ShadowBufferCamera2 = game::exe::var::text::ShadowBufferCamera2;   // "ShadowBufferCamera2"
constexpr u32 kText_ShadowBufferCamera3 = game::exe::var::text::ShadowBufferCamera3;   // "ShadowBufferCamera3"
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E18AD4 = global<s32>(game::exe::var::data::data_E18AD4);
inline Ref<SystemShadowTarget>& g_F8BBF0 = global<Ref<SystemShadowTarget>>(game::exe::var::data::waterRenderer);
inline Ref<Object_21>& g_F8D394 = global<Ref<Object_21>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 ShadowTargetExtents_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8A980, game::exe::fn::render::BSP_ShadowTargetExtents_Construct, self, {a1, a2}); }
inline s32 ShadowTargetExtents_Destroy(Word self) { return callVia<s32>(k3_00A8A9D0, game::exe::fn::render::BSP_ShadowTargetExtents_Destroy, self); }
inline s32 ShadowOwner_BuildViewportMatrix(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8AAA0, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, self, {a1, a2}); }
inline s32 DirectionalShadow_FitSingleView_Provisional(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A8AEB0, game::exe::fn::render::BSP_DirectionalShadow_FitSingleView_Provisional, self, {a1, a2, a3}); }
inline s32 DirectionalShadow_FitCascade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A8BD20, game::exe::fn::render::BSP_DirectionalShadow_FitCascade, self, {a1, a2, a3}); }
inline s32 ShadowJob_Get(Word self) { return callVia<s32>(k3_00A8E090, game::exe::fn::render::BSP_ShadowJob_Get, self); }
inline s32 DirectionalShadowOwner_Construct(Word self, Word a1) { return callVia<s32>(k3_00A8FA30, game::exe::fn::render::BSP_DirectionalShadowOwner_Construct, self, {a1}); }
inline Object_10* SystemShadowTarget_GetColorTexture(Word self) { return callVia<Object_10*>(k3_00A8FD90, game::exe::fn::render::SystemShadowTarget_GetColorTexture, self); }
inline Object_10* SystemShadowTarget_GetDepthTexture(Word self) { return callVia<Object_10*>(k3_00A8FDB0, game::exe::fn::render::SystemShadowTarget_GetDepthTexture, self); }
inline s32 RenderCommand_SetMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1BF50, game::exe::fn::render::BSP_RenderCommand_SetMetadata, self, {a1}); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, game::exe::fn::render::BSP_RenderCommandQueue_SetLastCommandMetadata, self, {a1}); }
inline s32 RenderCommand_SetDiagnosticName(Word self, Word a1) { return callVia<s32>(k3_00B1D910, game::exe::fn::render::BSP_RenderCommand_SetDiagnosticName, self, {a1}); }
inline s32 ShadowQueue_AppendCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1EB80, game::exe::fn::render::BSP_ShadowQueue_AppendCommand, self, {a1, a2}); }
inline RenderCommand* RenderCommand_ConstructWithSeparateOwner(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<RenderCommand*>(k3_00B1F1F0, game::exe::fn::render::BSP_RenderCommand_ConstructWithSeparateOwner, self, {a1, a2, a3, a4}); }
inline s32 RenderCommandQueue_SubmitDrawable(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B1F5E0, game::exe::fn::render::BSP_RenderCommandQueue_SubmitDrawable, self, {a1, a2, a3, a4}); }
inline s32 Viewport_SetMinimumDepth(Word self, Word a1) { return callVia<s32>(k3_00B1F750, game::exe::fn::scene::viewportSetNearest, self, {a1}); }
inline s32 Viewport_SetMaximumDepth(Word self, Word a1) { return callVia<s32>(k3_00B1F760, game::exe::fn::scene::viewportSetFarthest, self, {a1}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, game::exe::fn::render::startViewport, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline s32 D3D9Texture_SetReportedDimensions(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B3CEB0, game::exe::fn::render::setTextureSize, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return callVia<s32>(k3_00B6DFA0, game::exe::fn::effects::endNode, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline s32 Camera_SetExtraClipPlane(Word self, Word a1) { return callVia<s32>(k3_00B70410, game::exe::fn::planes::BSP_Camera_SetExtraClipPlane, self, {a1}); }
inline s32 Camera_ClearExtraClipPlane(Word self) { return callVia<s32>(k3_00B70470, game::exe::fn::planes::BSP_Camera_ClearExtraClipPlane, self); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return callVia<Camera*>(k3_00B71930, game::exe::fn::render::takeCamera, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return callVia<s32>(k3_00B71990, game::exe::fn::render::setViewport, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return callVia<Camera*>(k3_00B71A80, game::exe::fn::render::startCamera, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_26* FrameJobPool_GetSingleton(Word self) { return callVia<Object_26*>(k3_004C1130, game::exe::fn::app::BSP_FrameJobPool_GetSingleton, self); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return callVia<RenderCommandQueue*>(k3_004C11F0, game::exe::fn::render::commandQueue, self); }
}
}
