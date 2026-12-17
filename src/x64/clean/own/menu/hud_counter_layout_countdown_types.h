#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_counter_layout_countdown {
#pragma pack(push, 1)
struct HudCounter;
struct Object_2;
struct GuiText;
struct GuiWidget;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;

struct HudCounter {
    Ref<GuiWidget> root;
    Ref<Object_7> bar;
    Ref<GuiWidget> frame;
    Ref<GuiWidget> background;
    Ref<Object_8> field_10;
    Ref<Object_9> field_14;
    Ref<Object_10> barFrame;
    Ref<Object_11> barLight;
    Ref<Object_12> barDark;
    Ref<GuiText> firstText;
    Ref<GuiWidget> secondText;
    Ref<GuiWidget> edge;
    float place;
    u8 unknown_34[0x8];
    float origin;
    u8 unknown_40[0x14];
    float margin;
    u8 unknown_58[0x8];
    float fullWidth;
    u8 unknown_64[0x34];
    float field_98;
    s32 mode;
    s32 field_A0;
};
static_assert(sizeof(HudCounter) == 0xA4);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u32 field_24;
    float field_28;
    float field_2C;
    u32 field_30;
};
static_assert(sizeof(Object_2) == 0x34);
struct GuiText {
    u8 unknown_0[0x100];
    s32 alignment;
    u8 unknown_104[0x10];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct GuiWidget {
    u8 unknown_0[0x100];
    s32 secondPair;
};
static_assert(sizeof(GuiWidget) == 0x104);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
