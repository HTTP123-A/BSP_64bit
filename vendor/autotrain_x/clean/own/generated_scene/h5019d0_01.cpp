// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h5019d0_calls.h"

namespace game::h5019d0 {
namespace {
// 5019D0
void LoadingWorkItems_Resize(LoadingWorkItems* self, s32 count) {
    if (count > self->capacity) exe::ReserveNativeLoadingWorkItems(self, count);
    for (s32 i = self->count; i < count; ++i) {
        LoadingWorkItem* item = self->items.get() + i;
        if (!item) continue;
        item->name.construct();
        item->field_8 = 0;
        item->field_C = 0;
    }
    while (count < self->count) {
        --self->count;
        self->items[self->count].name.destroy();
    }
    self->count = count;
}

x32::Rep rows[] = {
    {0x5019D0, "auto_scene", "LoadingWorkItems_Resize", GAME_MEMBER(LoadingWorkItems_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
