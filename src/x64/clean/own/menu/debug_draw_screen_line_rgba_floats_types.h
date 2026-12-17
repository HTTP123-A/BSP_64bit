#pragma once
#include "../auto/auto_support.h"

namespace game::menu_debug_draw_screen_line_rgba_floats {
#pragma pack(push, 1)
struct DebugDraw;
struct Object_2;
struct Object_3;

struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(DebugDraw) == 0x10);
struct Object_2 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
