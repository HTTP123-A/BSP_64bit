#pragma once
#include "../auto/auto_support.h"

namespace game::menu_gui_scroller_update {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_2;
struct GuiWidget;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct InputBackend;

struct GuiScroller {
    Ref<GuiWidget> guiWidget_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    Ref<GuiWidget> guiWidget_28;
    float field_2C;
    u8 unknown_30[0x4];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x8];
    u8 dragging;
    u8 unknown_49[0x7];
    float field_50;
    float field_54;
    u8 field_58;
    u8 field_59;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(GuiScroller) == 0x5C);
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
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x36B4];
    float field_36B4;
    u8 unknown_36B8[0x5C];
    float field_3714;
};
static_assert(sizeof(Object_5) == 0x3718);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x60];
    float field_60;
};
static_assert(sizeof(Object_7) == 0x64);
struct InputBackend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputBackend) == 0x4);
#pragma pack(pop)
}
