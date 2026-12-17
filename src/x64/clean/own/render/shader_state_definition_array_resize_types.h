#pragma once
#include "../auto/auto_support.h"

namespace game::render_shader_state_definition_array_resize {
#pragma pack(push, 1)
struct ShaderStateDefinition {
    String name;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(ShaderStateDefinition) == 0x10);
struct ShaderStateDefinitionArray {
    Ref<ShaderStateDefinition> items;
    s32 count;
    s32 capacity;
};
#pragma pack(pop)
}
