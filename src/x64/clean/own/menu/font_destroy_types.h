#pragma once
#include "../auto/auto_support.h"

namespace game::menu_font_destroy {
#pragma pack(push, 1)
struct Font;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Font {
    u8 unknown_0[0x4];
    Ref<Object_4> glyphMapHead;
    s32 font;
    String field_C;
    u8 unknown_14[0xC];
    String field_20;
    String field_28;
    String field_30;
    String field_38;
    String field_40;
    u8 unknown_48[0x1C];
    Ref<Object_5> field_64;
    Ref<Object_6> field_68;
};
static_assert(sizeof(Font) == 0x6C);
struct Object_3 {
    Ref<Font> font_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
