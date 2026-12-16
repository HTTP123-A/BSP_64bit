// by hand: fix_scene, 15.12.2026; the judge: proven
#include "ha8fa30_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ha8fa30 {
namespace {
// A8FA30
// four views share one texture, each has a quarter of it
DirectionalShadowOwner* DirectionalShadowOwner_Construct(DirectionalShadowOwner* self, s32 arg1) {
    exe::DirectionalShadowBase_Construct(self, arg1);
    self->vtable = kTable_DirectionalShadowOwner;
    for (u32 i = 0; i < 4; ++i) {
        Pair origin{i & 1 ? self->width / 2 : 0, i & 2 ? self->height / 2 : 0};
        exe::Viewport_SetOrigin(self->viewports[i], &origin);
        Pair size{self->width / 2, self->height / 2};
        exe::Viewport_SetDimensions(self->viewports[i], &size);
        Matrix matrix{};
        exe::Matrix_Copy4x4X87(&self->viewportMatrices[i], exe::ShadowOwner_BuildViewportMatrix(self, &matrix, self->viewports[i]));
    }
    const s32 color = exe::ShadowTarget_GetField14(g_F8BBF0);
    for (Ref<FrameTargets>& targets : self->frameTargets) {
        auto* room = as<FrameTargets>(allocate(sizeof(FrameTargets)));
        targets.address = room ? addressOf(exe::FrameTargets_Construct(room)) : 0;
        exe::FrameTargets_SetColorSurface(targets, 0, color);
        exe::FrameTargets_SetDepthSurface(targets, exe::ShadowTarget_GetField1C(g_F8BBF0));
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DirectionalShadowOwner_Construct), "auto_render", "DirectionalShadowOwner_Construct", GAME_MEMBER(DirectionalShadowOwner_Construct)},
};
extern "C" const x32::Fn k3a_00A8FA30 = GAME_MEMBER(DirectionalShadowOwner_Construct); extern "C" void k3_00A8FA30(x32::Cpu& c) { k3a_00A8FA30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
