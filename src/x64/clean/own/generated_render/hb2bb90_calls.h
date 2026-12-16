#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb2bb90_types.h"

namespace game::hb2bb90 {
constexpr u32 kText_DebugSpheres = 0xD5E7B8;   // "DebugSpheres"
constexpr u32 kText_debugshader_mshd = 0xD5E788;   // "debugshader.mshd"
constexpr u32 kText_pf43cc_mvfm = 0xD5E77C;   // "pf43cc.mvfm"
inline Ref<FrameObjects>& g_frameObjects = global<Ref<FrameObjects>>(0x108FE88);
namespace exe {
inline s32 RendererRecords24_Reserve(Word self, Word a1) { return call<s32>(0xB229D0, self, {a1}); }
inline s32 ShaderConstants_GatherAndUploadSystemPrefix(Word self, Word edx_) { return callRegisters<s32>(0xB46A70, self, edx_); }
inline GeneratedModel* D3D9Renderer_CreateGeneratedModel(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<GeneratedModel*>(0xB4C700, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 RenderEntry_Initialize(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xB51A20, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline Object_9* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_9*>(0xB73260, self, {a1}); }
inline Object_11* MeshObject_GetElement(Word self, Word a1) { return call<Object_11*>(0xB732C0, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
