// by hand: fix_scene, 15.12.2026; the judge: proven
#include "renderer_surface_save_capture_opaque_render_targ_calls.h"

namespace game::render_renderer_surface_save_capture_opaque_render_targ {
namespace {
// B23C50
void RendererSurfaceSave_CaptureOpaqueRenderTarget(D3D9Renderer* self, s32* to) {
    if (*to == 0) return;
    auto* rendererSurfaceSave = &self->field_1D2C;
    self->field_1D24.address = addressOf(exe::RendererSurfaceSave_AcquireProducerSurface(rendererSurfaceSave, self->field_1A10));
    auto* result = callVirtual<Object_5*>(self, 74 /* Provisional */, {0});
    exe::function_C2DFD4(self->field_1D24, 0, 0, result->field_2C, 0, 0, 1, 0);
    Object_3 local{};
    callInterface(self->field_1D24.get(), 12, {&local.field_8});
    callInterface(self->field_1D24.get(), 13, {&local, 0, 0});
    auto* child_4 = local.field_4.get();
    for (u32 i = 0u; i < u32(local.field_24 * local.field_20); ++i) child_4[i] |= 0xFF000000u;
    callInterface(self->field_1D24.get(), 14, {});
    callInterface(self->field_1D24.get(), 12, {&local.field_8});
    exe::RendererSurfaceSave_PublishFilename(rendererSurfaceSave, to);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::RendererSurfaceSave_CaptureOpaqueRenderTarget), "render_renderer_surface_save_capture_opaque_render_targ", "RendererSurfaceSave_CaptureOpaqueRenderTarget", GAME_MEMBER(RendererSurfaceSave_CaptureOpaqueRenderTarget)},
};
const bool installed = install(rows);
}  // namespace
}
