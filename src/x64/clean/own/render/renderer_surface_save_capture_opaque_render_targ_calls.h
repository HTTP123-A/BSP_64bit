#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "renderer_surface_save_capture_opaque_render_targ_types.h"

namespace game::render_renderer_surface_save_capture_opaque_render_targ {

namespace exe {
inline Object_4* RendererSurfaceSave_AcquireProducerSurface(Word self, Word a1) { return callVia<Object_4*>(k3_00B5E380, game::exe::fn::render::BSP_RendererSurfaceSave_AcquireProducerSurface, self, {a1}); }
inline s32 RendererSurfaceSave_PublishFilename(Word self, Word a1) { return callVia<s32>(k3_00B5E490, game::exe::fn::render::BSP_RendererSurfaceSave_PublishFilename, self, {a1}); }
inline s32 function_C2DFD4(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(game::exe::fn::other::fn_C2DFD4, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
