// xrendera8dde0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrendera8dde0e_types.h"

namespace game::xrendera8dde0e {
constexpr u32 kTable_DirectionalShadowOwner = 0xD5B574;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_ShadowDepthTarget = 0xD5B5E8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_SHBU = 0xD5B5D0;   // "SHBU"
constexpr u32 kText_ShadowBufferCamera0 = 0xD5B5BC;   // "ShadowBufferCamera0"
constexpr u32 kText_ShadowBufferCamera1 = 0xD5B5A8;   // "ShadowBufferCamera1"
constexpr u32 kText_ShadowBufferCamera2 = 0xD5B594;   // "ShadowBufferCamera2"
constexpr u32 kText_ShadowBufferCamera3 = 0xD5B580;   // "ShadowBufferCamera3"
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E18AD4 = global<s32>(0xE18AD4);
inline Ref<SystemShadowTarget>& g_F8BBF0 = global<Ref<SystemShadowTarget>>(0xF8BBF0);
inline Ref<Object_21>& g_F8D394 = global<Ref<Object_21>>(0xF8D394);
namespace exe {
inline s32 ShadowTargetExtents_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8A980, 0xA8A980, self, {a1, a2}); }
inline s32 ShadowTargetExtents_Destroy(Word self) { return callVia<s32>(k3_00A8A9D0, 0xA8A9D0, self); }
inline s32 ShadowOwner_BuildViewportMatrix(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8AAA0, 0xA8AAA0, self, {a1, a2}); }
inline s32 DirectionalShadow_FitSingleView_Provisional(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA8AEB0, self, {a1, a2, a3}); }
inline s32 DirectionalShadow_FitCascade(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA8BD20, self, {a1, a2, a3}); }
inline s32 ShadowJob_Get(Word self) { return call<s32>(0xA8E090, self); }
inline s32 DirectionalShadowOwner_Construct(Word self, Word a1) { return callVia<s32>(k3_00A8FA30, 0xA8FA30, self, {a1}); }
inline Object_10* SystemShadowTarget_GetColorTexture(Word self) { return call<Object_10*>(0xA8FD90, self); }
inline Object_10* SystemShadowTarget_GetDepthTexture(Word self) { return call<Object_10*>(0xA8FDB0, self); }
inline s32 RenderCommand_SetMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1BF50, 0xB1BF50, self, {a1}); }
inline s32 RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { return callVia<s32>(k3_00B1CB50, 0xB1CB50, self, {a1}); }
inline s32 RenderCommand_SetDiagnosticName(Word self, Word a1) { return call<s32>(0xB1D910, self, {a1}); }
inline s32 ShadowQueue_AppendCommand(Word self, Word a1, Word a2) { return call<s32>(0xB1EB80, self, {a1, a2}); }
inline RenderCommand* RenderCommand_ConstructWithSeparateOwner(Word self, Word a1, Word a2, Word a3, Word a4) { return call<RenderCommand*>(0xB1F1F0, self, {a1, a2, a3, a4}); }
inline s32 RenderCommandQueue_SubmitDrawable(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB1F5E0, self, {a1, a2, a3, a4}); }
inline s32 Viewport_SetMinimumDepth(Word self, Word a1) { return callVia<s32>(k3_00B1F750, 0xB1F750, self, {a1}); }
inline s32 Viewport_SetMaximumDepth(Word self, Word a1) { return callVia<s32>(k3_00B1F760, 0xB1F760, self, {a1}); }
inline Viewport* Viewport_Construct(Word self) { return callVia<Viewport*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Viewport_SetDimensions(Word self, Word a1) { return callVia<s32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline s32 D3D9Texture_SetReportedDimensions(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B3CEB0, 0xB3CEB0, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline s32 Camera_SetExtraClipPlane(Word self, Word a1) { return call<s32>(0xB70410, self, {a1}); }
inline s32 Camera_ClearExtraClipPlane(Word self) { return call<s32>(0xB70470, self); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Camera* Camera_Construct(Word self, Word a1) { return call<Camera*>(0xB71A80, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_26* FrameJobPool_GetSingleton(Word self) { return call<Object_26*>(0x4C1130, self); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
}
}
