// xmenuac85a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuac85a0e {
#pragma pack(push, 1)
struct GuiScrollbar;
struct Object_2;
struct Object_4;
struct TaggedValue;
struct Object_6;
struct Object_7;
struct GuiWidget;
struct Object_9;
struct GuiGrid;
struct CharacterString;
struct Logic_error_std;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct GuiScrollbar {
    u8 unknown_0[0x20];
    float size;
    float field_24;
    u8 unknown_28[0xC4];
    float value;
    float field_F0;
    float maximum;
    s32 field_F8;
};
static_assert(sizeof(GuiScrollbar) == 0xFC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct TaggedValue {
    s32 tag;
    float value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_6 {
    s32 field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    float field_0;
};
static_assert(sizeof(Object_7) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct GuiGrid {
    u8 unknown_0[0x110];
    float offset;
    float field_114;
};
static_assert(sizeof(GuiGrid) == 0x118);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    float field_0;
    Object_13 field_4;
    u32 field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_18) == 0x18);
struct Object_19 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x8];
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
#pragma pack(pop)
}
