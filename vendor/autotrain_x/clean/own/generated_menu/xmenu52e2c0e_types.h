// xmenu52e2c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu52e2c0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct CreditsScreen;
struct FrontEnd;
struct GuiWidget;
struct Object_9;
struct CharacterString;
struct Logic_error_std;
struct Object_12;
struct Bad_alloc_std;
struct FrontEndManager;

struct Object_1 {
    s32 field_0;
    String field_4;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    Ref<Object_12> field_28;
};
static_assert(sizeof(Object_1) == 0x2C);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_3) == 0x24);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct CreditsScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x10];
    Ref<GuiWidget> guiWidget_1C;
    float field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u8 unknown_48[0x8];
    s32 field_50;
    s32 field_54;
    s32 field_58;
};
static_assert(sizeof(CreditsScreen) == 0x5C);
struct FrontEnd {
    u8 unknown_0[0x21EC];
    float field_21EC;
};
static_assert(sizeof(FrontEnd) == 0x21F0);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_9 {
    u8 unknown_0[0xF0];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_9) == 0xF4);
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
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
#pragma pack(pop)
}
