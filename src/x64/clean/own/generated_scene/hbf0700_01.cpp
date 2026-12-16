// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hbf0700_calls.h"

namespace game::hbf0700 {
namespace {
// BF0700
void ResourceReaderBuffer_Resize(ResourceReaderBuffer* self, s32 count) {
    if (count > self->capacity) exe::ResourceReaderBuffer_Reserve(self, count);
    for (s32 i = self->count; i < count; ++i) {
        if (ResourceReaderItem* item = self->items.get() + i) item->name.construct();
    }
    while (count < self->count) {
        --self->count;
        self->items[self->count].name.destroy();
    }
    self->count = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::resourceReaderBuffer::resize), "auto_scene", "ResourceReaderBuffer_Resize", GAME_MEMBER(ResourceReaderBuffer_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
