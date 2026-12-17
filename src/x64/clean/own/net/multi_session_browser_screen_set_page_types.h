#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_session_browser_screen_set_page {
#pragma pack(push, 1)
struct MultiSessionBrowserScreen;
struct InputManager;
struct FrontEndScreen;
struct Object_5;
struct Object_6;
struct Object_7;
struct MainMenuCommandBar;
struct Object_9;
struct GuiListbox;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;

struct MultiSessionBrowserScreen {
    u8 unknown_0[0x4];
    u8 animation;
    u8 field_5;
    u8 unknown_6[0x2];
    u32 field_8;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    u8 field_14;
    u8 unknown_15[0x1B];
    Ref<GuiListbox> sessionTab;
    u8 unknown_34[0x8];
    Ref<Object_11> field_3C;
    Ref<Object_12> field_40;
    u8 unknown_44[0x8];
    Ref<Object_13> field_4C;
    u8 field_50;
    u8 field_51;
    u8 unknown_52[0x36];
    Ref<Object_14> field_88;
    u8 unknown_8C[0x1D9];
    u8 field_265;
    u8 unknown_266[0x2];
    float field_268;
    u8 unknown_26C[0x4];
    float field_270;
    s32 field_274;
    u32 field_278;
    u8 unknown_27C[0x8];
    float field_284;
    u8 unknown_288[0x4];
    s32 field_28C;
    u8 unknown_290[0x10];
    u32 field_2A0;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2A4);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct Object_5 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_5) == 0x1FE8);
struct Object_6 {
    Ref<Object_7> field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
