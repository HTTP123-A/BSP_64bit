// scene_command.cpp - making and ending the order to draw one picture. The queue of these and how one is drawn: scene_render.cpp
#include "scene_command.h"
#include <cstring>
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
namespace exe = ::game::exe;

// B1EDC0
// the rest of the command was set to 0 by its constructors (B1F170, B1F1F0)
void prepareCommand(Command* self, Scene* scene, CameraFields* camera, CameraFields* sizeCamera, FrameTargets* targets) {
    auto* view = static_cast<View*>(allocate(sizeof(View)));
    std::memset(static_cast<void*>(view), 0, sizeof(View));
    view->table = exe::var::rdata::rdata_D5E5C4;
    view->users = 1;
    setRef(self->view, view);
    self->scene.set(scene);
    view->camera.set(camera);
    view->sizeCamera.set(sizeCamera);
    view->targets.set(targets);
    setRef(view->command, self);
    for (Counted<Batch>& batch : self->batches) setRef(batch, takeBatch(&batchPool()->unused));
    self->label.assign("X");
}

// B1DDD0
void endCommand(Command* self) {
    self->table = exe::var::rdata::rdata_D5E5E0;
    for (const Counted<Batch>& batch : self->batches) letGo(batch.get());
    for (Ref<InstanceGroup>& group : self->groups) {
        if (!group) continue;
        callVia(k3_00B1D760, exe::fn::other::BSP_InstanceGroup_Destroy, group);
        release(group.get());
        group.address = 0;
    }
    letGo(self->scene.get());
    self->scene.address = 0;
    letGo(self->view.get());
    self->view.address = 0;
    self->unknown38.destroy();
    self->groups.destroy();
    self->label.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderCommand_InitializeContextAndBatches), "render_scene_command", "prepareCommand", GAME_MEMBER(prepareCommand)},
    {EXE_ROW(fn::render::endCommand), "render_scene_command", "endCommand", GAME_MEMBER(endCommand)},
};
extern "C" const x32::Fn k3a_00B1EDC0 = GAME_MEMBER(prepareCommand); extern "C" void k3_00B1EDC0(x32::Cpu& c) { k3a_00B1EDC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1DDD0 = GAME_MEMBER(endCommand); extern "C" void k3_00B1DDD0(x32::Cpu& c) { k3a_00B1DDD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
