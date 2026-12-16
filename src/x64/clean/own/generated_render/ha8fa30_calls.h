#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha8fa30_types.h"

namespace game::ha8fa30 {
constexpr u32 kTable_DirectionalShadowOwner = 0xD5B5D8;   // table of functions
inline Ref<ShadowTarget>& g_F8BBF0 = global<Ref<ShadowTarget>>(0xF8BBF0);
namespace exe {
inline s32 ShadowOwner_BuildViewportMatrix(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8AAA0, 0xA8AAA0, self, {a1, a2}); }
inline void DirectionalShadowBase_Construct(Word self, Word a1) { call(0xA8E2E0, self, {a1}); }
inline s32 ShadowTarget_GetField14(Word self) { return call<s32>(0xA8FDA0, self); }
inline s32 ShadowTarget_GetField1C(Word self) { return call<s32>(0xA8FDC0, self); }
inline void Viewport_SetOrigin(Word self, Word a1) { callVia<u32>(k3_00B1F920, 0xB1F920, self, {a1}); }
inline void Viewport_SetDimensions(Word self, Word a1) { callVia<u32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline void FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { call(0xB1FAB0, self, {a1, a2}); }
inline void FrameTargets_SetDepthSurface(Word self, Word a1) { callVia<u32>(k3_00B1FB00, 0xB1FB00, self, {a1}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, 0xB1FBB0, self); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { call(0x4134F0, self, {a1}); }
}
}
