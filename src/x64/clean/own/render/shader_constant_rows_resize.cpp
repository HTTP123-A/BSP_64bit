// by hand: fix_scene, 15.12.2026; the judge: proven
#include "shader_constant_rows_resize_calls.h"

namespace game::render_shader_constant_rows_resize {
namespace {
// B580C0
void ShaderConstantRows_Resize(ShaderConstantRows* self, s32 count) {
    if (count > self->capacity) exe::ShaderConstantRows_Reserve(self, count);
    for (s32 i = self->count; i < count; ++i) {
        if (ShaderConstantRow* item = self->items.get() + i) item->name.construct();
    }
    while (count < self->count) {
        --self->count;
        self->items[self->count].name.destroy();
    }
    self->count = count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderConstantRows_Resize), "render_shader_constant_rows_resize", "ShaderConstantRows_Resize", GAME_MEMBER(ShaderConstantRows_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
