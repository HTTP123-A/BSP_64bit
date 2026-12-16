#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb2b580_types.h"

namespace game::hb2b580 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText__2DSprites = 0xD5E7AC;   // "2DSprites"
constexpr u32 kText__2dSpriteCamera = 0xD5E79C;   // "2dSpriteCamera"
constexpr u32 kText_debugshader_mshd = 0xD5E788;   // "debugshader.mshd"
constexpr u32 kText_pf43cc_mvfm = 0xD5E77C;   // "pf43cc.mvfm"
inline Ref<FrameObjects>& g_frameObjects = global<Ref<FrameObjects>>(0x108FE88);
namespace exe {
inline s32 RendererRecords40_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B22A70, 0xB22A70, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegisters<s32>(0xB46A70, self, edx_); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<GeneratedModel*>(0xB4C700, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xB51A20, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Camera_SetProjectionMatrix(Word self, Word a1) { return call<s32>(0xB6FD60, self, {a1}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline Camera* Camera_Construct(Word self, Word a1) { return call<Camera*>(0xB71A80, self, {a1}); }
inline Object_7* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_7*>(0xB73260, self, {a1}); }
inline Object_12* MeshObject_GetElement(Word self, Word a1) { return call<Object_12*>(0xB732C0, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
