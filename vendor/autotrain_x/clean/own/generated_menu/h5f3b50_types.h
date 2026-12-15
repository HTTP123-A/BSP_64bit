#pragma once
#include "../auto/auto_support.h"

namespace game::h5f3b50 {
#pragma pack(push, 1)
struct Object_2;
struct OptionsScreen;
struct Object_4;
struct GuiWidget;
struct Object_6;
struct Object_7;
struct GuiListbox;
struct Object_9;
struct Object_10;
struct Object_11;
struct MainMenuCommandOwner;

struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct OptionsScreen {
    u8 unknown_0[0x8];
    Object_2 listListener;
    u32 widgetListener;
    u8 unknown_10[0x74];
    Ref<GuiListbox> listB;
    Ref<GuiListbox> list;
    u8 unknown_8C[0x10];
    Ref<GuiWidget> guiWidget_9C;
    u8 unknown_A0[0x1B0];
    u8 field_250;
    u8 field_251;
    u8 unknown_252[0x2];
    Ref<Object_10> field_254;
    Ref<Object_11> field_258;
};
static_assert(sizeof(OptionsScreen) == 0x25C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct Object_6 {
    u8 unknown_0[0x12];
    u8 items_12[1];
    u8 unknown_13[0x1];
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_7 {
    u8 unknown_0[0x61F];
    u8 field_61F;
};
static_assert(sizeof(Object_7) == 0x620);
struct GuiListbox {
    u8 unknown_0[0x100];
    Ref<Object_9> secondPair;
    u8 unknown_104[0x8];
    Ref<Object_9> field_10C;
    u8 unknown_110[0x1C];
    float field_12C;
    float field_130;
    float field_134;
};
static_assert(sizeof(GuiListbox) == 0x138);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct MainMenuCommandOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandOwner) == 0x4);
#pragma pack(pop)
}
