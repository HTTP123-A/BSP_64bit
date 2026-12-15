// xmenu5d20a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5d20a0e {
#pragma pack(push, 1)
struct Object_2;
struct MultiErrorScreen;
struct GuiWidget;
struct Session;
struct FrontEnd;
struct Object_6;
struct GuiManager;
struct WideString;
struct GuiText;
struct Object_11;
struct FrontEndScreen;
struct Object_13;
struct Object_14;
struct HudPauseMultiScreen;
struct Object_17;
struct Object_16;
struct Object_18;
struct Object_19;
struct XenonSystemManager;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct MultiErrorScreen {
    u8 base[8];
    s32 buttonA;
    s32 field_C;
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiText> guiText_14;
    Ref<GuiWidget> buttonB;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> guiWidget_2C;
    u32 field_30;
    u8 unknown_34[0xC];
    u32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(MultiErrorScreen) == 0x58);
struct GuiWidget {
    u8 vtable;
    u8 unknown_1[0x113];
    float field_114;
    u8 unknown_118[0x9C];
    u8 field_1B4;
    u8 unknown_1B5[0x3];
    float field_1B8;
    float field_1BC;
};
static_assert(sizeof(GuiWidget) == 0x1C0);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x1EF0];
    Session field_1EF0;
    u8 unknown_1EF4[0xF0];
    s32 field_1FE4;
};
static_assert(sizeof(FrontEnd) == 0x1FE8);
struct Object_6 {
    u8 unknown_0[0xF0];
    Ref<GuiWidget> guiWidget_F0;
};
static_assert(sizeof(Object_6) == 0xF4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct WideString {
    Ref<char> length;
    Ref<char> text;
};
static_assert(sizeof(WideString) == 0x8);
struct GuiText {
    u8 unknown_0[0xEC];
    WideString text;
};
static_assert(sizeof(GuiText) == 0xF4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0xD4];
    u8 field_D4;
    u8 unknown_D5[0x3];
};
static_assert(sizeof(Object_14) == 0xD8);
struct HudPauseMultiScreen {
    u8 unknown_0[0x14];
    s32 left;
};
static_assert(sizeof(HudPauseMultiScreen) == 0x18);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<u8> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_16 {
    u8 unknown_0[0xEC];
    Object_17 field_EC;
};
static_assert(sizeof(Object_16) == 0xF4);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
