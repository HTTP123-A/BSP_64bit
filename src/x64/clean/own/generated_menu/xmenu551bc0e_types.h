// xmenu551bc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu551bc0e {
#pragma pack(push, 1)
struct GuiScroller;
struct ControlBindingScreen;
struct Object_4;
struct GuiWidget;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct GuiManager;
struct Length_error_std;
struct Object_15;
struct CharacterString;
struct Logic_error_std;
struct Object_18;
struct InputSettings;
struct GuiText;
struct SizedStoragePool;
struct GuiListbox;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct ControlBindingScreen {
    u32 table;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<GuiListbox> guiListbox_20;
    u8 unknown_24[0x10];
    Ref<GuiText> guiText_34;
    u8 unknown_38[0x4];
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x9C];
    s32 field_E0;
    u8 field_E4;
    u8 unknown_E5[0x77];
    s32 field_15C;
    u8 unknown_160[0xC];
    s32 field_16C;
    s32 field_170;
    s32 field_174;
    s32 field_178;
    s32 field_17C;
    s32 field_180;
    String field_184;
    u8 field_18C;
    u8 unknown_18D[0x3];
    s32 field_190;
    u8 unknown_194[0xC];
    GuiScroller field_1A0;
    u8 unknown_1A4[0x38];
    u8 field_1DC;
    u8 unknown_1DD[0x23];
    Ref<Object_4> field_200;
    u8 unknown_204[0xC];
    Ref<GuiWidget> guiWidget_210;
};
static_assert(sizeof(ControlBindingScreen) == 0x214);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
};
static_assert(sizeof(GuiWidget) == 0x20);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_9) == 0x2);
struct Object_10 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
    String field_C;
    u8 unknown_14[0x84];
    u8 field_98;
    u8 field_99;
    u8 unknown_9A[0x2];
};
static_assert(sizeof(Object_11) == 0x9C);
struct Object_12 {
    Ref<String> field_0;
    Ref<char> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    u32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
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
struct Object_18 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_11> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_18) == 0xC);
struct InputSettings {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
};
static_assert(sizeof(InputSettings) == 0x1C);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
#pragma pack(pop)
}
