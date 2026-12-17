#pragma once
#include "../auto/auto_support.h"

namespace game::menu_gui_text_describe_properties {
#pragma pack(push, 1)
struct GuiText;
struct Object_2;
struct Object_3;
struct TaggedValue;
struct Object_5;

struct GuiText {
    u8 unknown_0[0xF8];
    s32 field_F8;
    u8 field_FC;
    u8 unknown_FD[0x3];
    s32 alignment;
    s32 field_104;
    u8 unknown_108[0x4];
    float field_10C;
    u8 unknown_110[0x8];
    u8 field_118;
    u8 unknown_119[0x3];
    u32 field_11C;
    u8 unknown_120[0xC];
    u32 field_12C;
    u8 unknown_130[0xC];
    u32 field_13C;
    u8 unknown_140[0xC];
    u32 field_14C;
    u8 unknown_150[0xC];
    u8 field_15C;
    u8 unknown_15D[0x7];
    float field_164;
    u32 field_168;
    u8 unknown_16C[0x54];
    s32 field_1C0;
    s32 field_1C4;
    u8 unknown_1C8[0x4];
    s32 field_1CC;
    s32 field_1D0;
    u8 unknown_1D4[0x4];
    float glyphScale;
};
static_assert(sizeof(GuiText) == 0x1DC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
#pragma pack(pop)
}
