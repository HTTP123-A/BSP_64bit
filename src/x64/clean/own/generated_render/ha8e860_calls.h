#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha8e860_types.h"

namespace game::ha8e860 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_SHBU = 0xD5B5D0;   // "SHBU"
inline Ref<Object_6>& g_F8BBF0 = global<Ref<Object_6>>(0xF8BBF0);
inline Ref<FoliageSystem>& g_F8C210 = global<Ref<FoliageSystem>>(0xF8C210);
namespace exe {
inline s32 ShadowOwner_BuildViewportMatrix(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8AAA0, 0xA8AAA0, self, {a1, a2}); }
inline void DirectionalShadow_FitSingleView_Provisional(Word self, Word a1, Word a2, Word a3) { call(0xA8AEB0, self, {a1, a2, a3}); }
inline void FoliageSystem_RenderForCamera_Provisional(Word self, Word scene, float a2) { call(0xAD7A30, self, {scene, a2}); }
inline void RenderCommandQueue_SetLastCommandMetadata(Word self, Word a1) { callVia<u32>(k3_00B1CB50, 0xB1CB50, self, {a1}); }
inline void RenderCommandQueue_SubmitScene(Word self, Word a1, Word camera, Word a3, const String& tag) { call(0xB1F4D0, self, {a1, camera, a3, tag.length, tag.characters}); }
inline void Camera_SetViewport(Word self, Word a1) { call(0xB71990, self, {a1}); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { call(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline void NativeString_Assign(Word self, Word a1) { callVia<u32>(k3_0041E870, 0x41E870, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton() { return call<RenderCommandQueue*>(0x4C11F0, 0); }
}
}
