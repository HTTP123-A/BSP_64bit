#pragma once
#include "../auto/auto_support.h"

namespace game::h5eef60 {
#pragma pack(push, 1)
struct HudObjectivesScreen;
struct Object_2;
struct Object_3;
struct GuiListbox;
struct Object_5;
struct GuiText;
struct GuiWidget;
struct Object_8;
struct Object_9;
struct Object_10;

struct HudObjectivesScreen {
    u8 unknown_0[0x14];
    Ref<Object_10> field_14;
    u8 unknown_18[0x4];
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiText> guiText_28;
    u8 unknown_2C[0x8];
    Ref<GuiListbox> guiListbox_34;
    u8 unknown_38[0x4];
    Ref<GuiWidget> guiWidget_3C;
    u8 unknown_40[0x4];
    Ref<Ref<GuiWidget>> field_44;
    u8 unknown_48[0xC];
    Ref<Ref<Object_3>> field_54;
    s32 field_58;
    u8 unknown_5C[0x4];
    u32 field_60;
    u8 field_64;
    u8 field_65;
    u8 unknown_66[0x2];
    Ref<Object_3> field_68;
    Ref<Object_3> field_6C;
    u8 field_70;
    u8 unknown_71[0x3];
};
static_assert(sizeof(HudObjectivesScreen) == 0x74);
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
    float field_24;
    float field_28;
    float field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(Object_2) == 0x3C);
struct Object_3 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_3) == 0x20);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct Object_5 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct GuiText {
    u8 unknown_0[0x108];
    Ref<Object_9> font;
    u8 unknown_10C[0x4];
    s32 field_110;
};
static_assert(sizeof(GuiText) == 0x114);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x14];
    u16 field_14;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
