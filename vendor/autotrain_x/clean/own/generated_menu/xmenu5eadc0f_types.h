// xmenu5eadc0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5eadc0f {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct MultiModeSelectorScreen;
struct Object_6;
struct GuiWidget;
struct GuiManager;
struct Object_8;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    Ref<GuiWidget> guiWidget_0;
    Ref<GuiWidget> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MultiModeSelectorScreen {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x4];
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    GuiScroller field_3C;
    u8 unknown_40[0x58];
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> guiWidget_A4;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiWidget> guiWidget_AC;
    Ref<GuiWidget> guiWidget_B0;
    Ref<GuiWidget> guiWidget_B4;
    Ref<GuiWidget> guiWidget_B8;
    Ref<GuiWidget> guiWidget_BC;
    Object_3 field_C0;
    Ref<GuiWidget> guiWidget_C8;
    Ref<GuiWidget> guiWidget_CC;
    Ref<GuiWidget> guiWidget_D0;
    Ref<GuiWidget> guiWidget_D4;
    Ref<GuiWidget> guiWidget_D8;
    float field_DC;
};
static_assert(sizeof(MultiModeSelectorScreen) == 0xE0);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x30];
    Object_6 hitOffset;
    u8 unknown_38[0x40];
    u8 handlesInput;
    u8 unknown_79[0xB3];
    float field_12C;
    float field_130;
    float field_134;
};
static_assert(sizeof(GuiWidget) == 0x138);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
