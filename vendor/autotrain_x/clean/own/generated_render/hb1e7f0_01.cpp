// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb1e7f0_calls.h"

namespace game::hb1e7f0 {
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
    {0xB1E7F0, "auto_render", "RenderQueueRows_Resize", GAME_MEMBER(RenderQueueRows_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
