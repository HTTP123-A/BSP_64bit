// by hand: fix_scene, 15.12.2026; the judge: proven
#include "loading_work_items_resize_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_loading_work_items_resize {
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
    {EXE_ROW(fn::loadingWorkItems::resize), "scene_loading_work_items_resize", "LoadingWorkItems_Resize", GAME_MEMBER(LoadingWorkItems_Resize)},
};
extern "C" const x32::Fn k3a_005019D0 = GAME_MEMBER(LoadingWorkItems_Resize); extern "C" void k3_005019D0(x32::Cpu& c) { k3a_005019D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
