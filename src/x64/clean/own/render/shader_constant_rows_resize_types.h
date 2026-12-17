#pragma once
#include "../auto/auto_support.h"

namespace game::render_shader_constant_rows_resize {
#pragma pack(push, 1)
struct ShaderConstantRow {
    s32 field_0;
    String name;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ShaderConstantRow) == 0x1C);
struct ShaderConstantRows {
    Ref<ShaderConstantRow> items;
    s32 count;
    s32 capacity;
};
#pragma pack(pop)
}
