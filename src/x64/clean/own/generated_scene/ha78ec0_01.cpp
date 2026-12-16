// by hand: fix_scene, 15.12.2026; the judge: proven
#include "ha78ec0_calls.h"

namespace game::ha78ec0 {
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
    {EXE_ROW(fn::other::BSP_DialogChannelRecords_Resize), "auto_scene", "DialogChannelRecords_Resize", GAME_MEMBER(DialogChannelRecords_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
