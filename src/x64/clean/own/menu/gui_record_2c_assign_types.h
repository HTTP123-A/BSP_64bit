#pragma once
#include "../auto/auto_support.h"

namespace game::menu_gui_record_2c_assign {
#pragma pack(push, 1)
struct GuiRecord2C;
struct Object_4;
struct Object_3;

struct GuiRecord2C {
    s32 field_0;
    String field_4;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(GuiRecord2C) == 0x2C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Object_4 field_1C;
};
static_assert(sizeof(Object_3) == 0x2C);
#pragma pack(pop)
}
