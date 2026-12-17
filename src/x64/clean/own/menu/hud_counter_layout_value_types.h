#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_counter_layout_value {
#pragma pack(push, 1)
struct HudCounter;
struct Object_3;
struct GuiText;
struct GuiWidget;
struct Object_6;
struct SizedStoragePool;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;

struct HudCounter {
    Ref<GuiWidget> root;
    Ref<Object_8> bar;
    Ref<GuiWidget> frame;
    Ref<GuiWidget> background;
    Ref<Object_9> field_10;
    Ref<Object_10> field_14;
    Ref<Object_11> barFrame;
    Ref<Object_12> barLight;
    Ref<Object_13> barDark;
    Ref<GuiText> firstText;
    Ref<GuiText> secondText;
    Ref<GuiWidget> edge;
    float place;
    u8 unknown_34[0x8];
    float origin;
    u8 unknown_40[0x14];
    float margin;
    u8 unknown_58[0x8];
    float fullWidth;
    u8 unknown_64[0x24];
    String first;
    String second;
    u8 unknown_98[0x4];
    s32 mode;
};
static_assert(sizeof(HudCounter) == 0xA0);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u32 field_1C;
    float field_20;
    float field_24;
    u32 field_28;
};
static_assert(sizeof(Object_3) == 0x2C);
struct GuiText {
    u8 unknown_0[0xFC];
    u8 field_FC;
    u8 unknown_FD[0x3];
    s32 alignment;
    u8 unknown_104[0x10];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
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
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
