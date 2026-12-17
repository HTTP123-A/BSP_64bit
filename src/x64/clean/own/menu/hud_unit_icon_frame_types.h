#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_unit_icon_frame {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x808];
    u8 field_808;
    u8 unknown_809[0x3];
};
static_assert(sizeof(Object_2) == 0x80C);
#pragma pack(pop)
}
