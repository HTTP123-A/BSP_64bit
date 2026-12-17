#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha8fa30_types.h"

namespace game::ha8fa30 {
constexpr u32 kTable_DirectionalShadowOwner = game::exe::var::rdata::rdata_D5B5D8;   // table of functions
inline Ref<ShadowTarget>& g_F8BBF0 = global<Ref<ShadowTarget>>(game::exe::var::data::waterRenderer);
namespace exe {
inline s32 ShadowOwner_BuildViewportMatrix(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A8AAA0, game::exe::fn::render::BSP_ShadowOwner_BuildViewportMatrix, self, {a1, a2}); }
inline void DirectionalShadowBase_Construct(Word self, Word a1) { callVia<u32>(k3_00A8E2E0, game::exe::fn::render::BSP_DirectionalShadowBase_Construct, self, {a1}); }
inline s32 ShadowTarget_GetField14(Word self) { return callVia<s32>(k3_00A8FDA0, game::exe::fn::render::BSP_ShadowTarget_GetField14, self); }
inline s32 ShadowTarget_GetField1C(Word self) { return callVia<s32>(k3_00A8FDC0, game::exe::fn::render::BSP_ShadowTarget_GetField1C, self); }
inline void Viewport_SetOrigin(Word self, Word a1) { callVia<u32>(k3_00B1F920, game::exe::fn::scene::viewportSetOrigin, self, {a1}); }
inline void Viewport_SetDimensions(Word self, Word a1) { callVia<u32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline void FrameTargets_SetColorSurface(Word self, Word a1, Word a2) { callVia<u32>(k3_00B1FAB0, game::exe::fn::render::colourTarget, self, {a1, a2}); }
inline void FrameTargets_SetDepthSurface(Word self, Word a1) { callVia<u32>(k3_00B1FB00, game::exe::fn::render::depthTarget, self, {a1}); }
inline FrameTargets* FrameTargets_Construct(Word self) { return callVia<FrameTargets*>(k3_00B1FBB0, game::exe::fn::render::startTargets, self); }
inline void Matrix_Copy4x4X87(Word self, Word a1) { callVia<u32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
}
}
