// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb57930_calls.h"

namespace game::hb57930 {
namespace {
// B57930
void ShaderStateDefinitionArray_Resize(ShaderStateDefinitionArray* self, s32 count) {
    if (count > self->capacity) exe::ShaderStateDefinitionArray_Reserve(self, count);
    for (s32 i = self->count; i < count; ++i) {
        if (ShaderStateDefinition* item = self->items.get() + i) item->name.construct();
    }
    while (count < self->count) {
        --self->count;
        self->items[self->count].name.destroy();
    }
    self->count = count;
}

x32::Rep rows[] = {
    {0xB57930, "auto_render", "ShaderStateDefinitionArray_Resize", GAME_MEMBER(ShaderStateDefinitionArray_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
