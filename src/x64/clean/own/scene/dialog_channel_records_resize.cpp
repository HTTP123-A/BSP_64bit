// by hand: fix_scene, 15.12.2026; the judge: proven
#include "dialog_channel_records_resize_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_dialog_channel_records_resize {
namespace {
// A78EC0
void DialogChannelRecords_Resize(DialogChannelRecords* self, s32 count) {
    if (count > self->capacity) exe::DialogChannelRecords_Reserve(self, count);
    for (s32 i = self->count; i < count; ++i) {
        if (DialogChannelRecord* item = self->items.get() + i) exe::DialogChannelRecord_Construct(item);
    }
    while (count < self->count) {
        --self->count;
        self->items[self->count].name.destroy();
    }
    self->count = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DialogChannelRecords_Resize), "scene_dialog_channel_records_resize", "DialogChannelRecords_Resize", GAME_MEMBER(DialogChannelRecords_Resize)},
};
extern "C" const x32::Fn k3a_00A78EC0 = GAME_MEMBER(DialogChannelRecords_Resize); extern "C" void k3_00A78EC0(x32::Cpu& c) { k3a_00A78EC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
