// by hand: fix_scene, 15.12.2026; the judge: proven
#include "queue_rows_resize_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_queue_rows_resize {
namespace {
// B1E7F0
void RenderQueueRows_Resize(RenderQueueRows* self, s32 count) {
    if (count > self->capacity) exe::RenderQueueRows_Reserve(self, count);
    for (s32 i = self->count; i < count; ++i) {
        if (RenderQueueRow* item = self->items.get() + i) item->name.construct();
    }
    while (count < self->count) {
        --self->count;
        self->items[self->count].name.destroy();
    }
    self->count = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderQueueRows_Resize), "render_queue_rows_resize", "RenderQueueRows_Resize", GAME_MEMBER(RenderQueueRows_Resize)},
};
extern "C" const x32::Fn k3a_00B1E7F0 = GAME_MEMBER(RenderQueueRows_Resize); extern "C" void k3_00B1E7F0(x32::Cpu& c) { k3a_00B1E7F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
