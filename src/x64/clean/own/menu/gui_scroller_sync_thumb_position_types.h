#pragma once
#include "../auto/auto_support.h"

namespace game::menu_gui_scroller_sync_thumb_position {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_2;
struct GuiWidget;

struct GuiScroller {
    u8 unknown_0[0xC];
    float field_C;
    u8 unknown_10[0xC];
    float field_1C;
    u8 unknown_20[0x8];
    Ref<GuiWidget> guiWidget_28;
    float field_2C;
    u8 unknown_30[0x4];
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(GuiScroller) == 0x40);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
