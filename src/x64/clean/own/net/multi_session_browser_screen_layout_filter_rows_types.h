#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_session_browser_screen_layout_filter_rows {
#pragma pack(push, 1)
struct Object_2;
struct GuiScroller;
struct MultiSessionBrowserScreen;
struct GuiWidget;
struct Object_5;

struct Object_2 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x44];
    Ref<GuiWidget> sessionTabOn;
    u8 unknown_48[0xC];
    Object_2 field_54;
    u8 unknown_5C[0x98];
    Ref<GuiWidget> guiWidget_F4;
    u8 unknown_F8[0x34];
    GuiScroller field_12C;
    u8 unknown_130[0x110];
    float field_240;
    u8 unknown_244[0x18];
    float refreshIn;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x260);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
