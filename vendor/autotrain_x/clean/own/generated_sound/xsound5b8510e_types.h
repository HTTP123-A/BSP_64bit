// xsound5b8510e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound5b8510e {
#pragma pack(push, 1)
struct VoiceLine;
struct Object_3;
struct GuiWidget;
struct Object_5;
struct Object_6;
struct Object_7;
struct GuiText;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct VoiceLine {
    u8 unknown_0[0x14];
    Ref<GuiWidget> guiWidget_14;
    u8 unknown_18[0x8];
    float field_20;
    float field_24;
    float field_28;
    s32 field_2C;
    u8 unknown_30[0x4];
    Ref<Object_7> field_34;
};
static_assert(sizeof(VoiceLine) == 0x38);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_5 {
    u8 unknown_0[0xA4];
    Ref<Object_6> field_A4;
};
static_assert(sizeof(Object_5) == 0xA8);
struct Object_6 {
    u8 unknown_0[0x2C];
    Ref<GuiWidget> guiWidget_2C;
    Ref<Object_12> field_30;
    Ref<GuiText> guiText_34;
    Ref<GuiText> guiText_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    u8 unknown_44[0x18];
    Ref<Object_9> field_5C;
    u8 field_60;
    u8 unknown_61[0x17];
    float field_78;
    float field_7C;
    float field_80;
};
static_assert(sizeof(Object_6) == 0x84);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct GuiText {
    u8 unknown_0[0xEC];
    s32 text;
    u8 unknown_F0[0x24];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<GuiWidget> guiWidget_14;
    u8 unknown_18[0x10];
    float field_28;
};
static_assert(sizeof(Object_10) == 0x2C);
struct Object_11 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
