#pragma once
#include "../auto/auto_support.h"

namespace game::menu_gui_named_value_array_resize {
#pragma pack(push, 1)
struct GuiNamedValueArray;
struct Object_2;

struct GuiNamedValueArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(GuiNamedValueArray) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
#pragma pack(pop)
}
