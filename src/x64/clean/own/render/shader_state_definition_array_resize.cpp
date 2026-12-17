// by hand: fix_scene, 15.12.2026; the judge: proven
#include "shader_state_definition_array_resize_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_shader_state_definition_array_resize {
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
    {EXE_ROW(fn::render::BSP_ShaderStateDefinitionArray_Resize), "render_shader_state_definition_array_resize", "ShaderStateDefinitionArray_Resize", GAME_MEMBER(ShaderStateDefinitionArray_Resize)},
};
extern "C" const x32::Fn k3a_00B57930 = GAME_MEMBER(ShaderStateDefinitionArray_Resize); extern "C" void k3_00B57930(x32::Cpu& c) { k3a_00B57930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
