// by hand: fix_scene, 15.12.2026; the judge: proven
#include "directional_shadow_owner_render_ground_ortho_vie_calls.h"

namespace game::render_directional_shadow_owner_render_ground_ortho_vie {
namespace {
// A8E860
void DirectionalShadowOwner_RenderGroundOrthoView(DirectionalShadowOwner* self, Scene* scene, s32 arg2, s32 arg3) {
    if (g_F8BBF0->field_C == 0 || g_F8BBF0->field_D == 0) return;
    Scene* before = self->scene.get();
    if (before != scene) {
        self->scene.address = addressOf(scene);
        hold(scene);
        letGo(before);
    }
    Matrix viewport{}, product{};
    exe::ShadowOwner_BuildViewportMatrix(self, &viewport, self->viewport);
    exe::Camera_SetViewport(self->camera, self->viewport);
    exe::DirectionalShadow_FitSingleView_Provisional(self, scene, arg2, arg3);
    exe::Matrix_Copy4x4X87(&self->groundMatrix, exe::Matrix_Multiply4x4(&self->field_44, &product, &viewport));
    for (s32 row = 0; row < 4; ++row) self->groundMatrix.m[row][2] = self->groundMatrixColumn[row];
    exe::FoliageSystem_RenderForCamera_Provisional(g_F8C210, scene, 1.0f);
    String tag{};                                                         // the callee frees it
    exe::NativeString_Assign(&tag, game::exe::var::text::SHBU);
    exe::RenderCommandQueue_SubmitScene(exe::RenderCommandQueue_GetSingleton(), self->field_34, self->camera, self->field_500, tag);
    CommandMetadata metadata{0, 98, 30};
    exe::RenderCommandQueue_SetLastCommandMetadata(exe::RenderCommandQueue_GetSingleton(), &metadata);
    if (self->scene) {
        letGo(self->scene.get());
        self->scene.address = 0;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_RenderGroundOrthoView), "render_directional_shadow_owner_render_ground_ortho_vie", "DirectionalShadowOwner_RenderGroundOrthoView", GAME_MEMBER(DirectionalShadowOwner_RenderGroundOrthoView)},
};
const bool installed = install(rows);
}  // namespace
}
