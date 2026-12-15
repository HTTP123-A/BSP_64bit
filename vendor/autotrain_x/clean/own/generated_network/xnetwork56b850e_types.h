// xnetwork56b850e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork56b850e {
#pragma pack(push, 1)
struct SessionBrowser;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_11;
struct Object_10;
struct Object_12;
struct GuiScroller;
struct MultiSessionBrowserScreen;
struct GuiWidget;
struct GuiText;
struct Object_17;
struct Object_18;
struct Object_19;
struct MainMenuCommandBar;
struct Object_21;
struct Object_22;
struct Object_23;

struct SessionBrowser {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(SessionBrowser) == 0x8);
struct Object_2 {
    Ref<SessionBrowser> sessionBrowser_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<SessionBrowser> sessionBrowser_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<Object_5> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_5> field_0;
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_11 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_10 {
    u8 field_0;
    Object_11 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u32 field_C;
    u8 items_10[5];
    u8 field_15;
    u8 field_16;
    u8 field_17;
    u8 field_18;
    u8 items_19[59];
    Object_12 field_54;
    u8 unknown_5C[0xC];
    Ref<GuiWidget> guiWidget_68;
    Ref<GuiWidget> thirdThumb;
    Ref<GuiWidget> thirdArrows;
    Ref<GuiWidget> guiWidget_74;
    u8 unknown_78[0xD];
    u8 field_85;
    u8 unknown_86[0x66];
    Ref<GuiWidget> guiWidget_EC;
    u8 field_F0;
    u8 field_F1;
    u8 unknown_F2[0x2];
    Ref<GuiWidget> guiWidget_F4;
    u8 unknown_F8[0x8];
    s32 field_100;
    float field_104;
    float field_108;
    float field_10C;
    u8 unknown_110[0x1C];
    GuiScroller field_12C;
    u8 unknown_130[0x110];
    float field_240;
    s32 field_244;
    s32 field_248;
    s32 field_24C;
    s32 field_250;
    s32 field_254;
    s32 field_258;
    float refreshIn;
    u8 unknown_260[0x4];
    u8 field_264;
    u8 unknown_265[0x3B];
    u32 field_2A0;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2A4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiText {
    u8 unknown_0[0x30];
    float hitOffset;
    float field_34;
    u8 unknown_38[0xA0];
    s32 field_D8;
    u8 unknown_DC[0x114];
    u8 field_1F0;
    u8 unknown_1F1[0x3];
};
static_assert(sizeof(GuiText) == 0x1F4);
struct Object_17 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_19) == 0x8);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_21 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_21) == 0x1FE8);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
