// xmenu5e7b10f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5e7b10f {
#pragma pack(push, 1)
struct GuiScroller;
struct MultiMainMenuScreen;
struct Object_4;
struct Object_5;
struct AwardRecord;
struct GuiWidget;
struct GuiManager;
struct Object_9;
struct GUI;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiMainMenuScreen {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x8];
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> modeList;
    Ref<GuiWidget> innerList;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    Ref<GuiWidget> guiWidget_44;
    Ref<GuiWidget> guiWidget_48;
    Ref<GuiWidget> guiWidget_4C;
    Ref<GuiWidget> guiWidget_50;
    Ref<GuiWidget> selectionF4;
    Ref<GuiWidget> guiWidget_58;
    Ref<GuiWidget> guiWidget_5C;
    Ref<GuiWidget> guiWidget_60;
    Ref<GuiWidget> guiWidget_64;
    Ref<GuiWidget> guiWidget_68;
    GuiScroller scroller;
    u8 unknown_70[0x58];
    Ref<GuiWidget> guiWidget_C8;
    Ref<GuiWidget> guiWidget_CC;
    Ref<GuiWidget> guiWidget_D0;
    Ref<GuiWidget> guiWidget_D4;
    Ref<GuiWidget> achievements;
    Ref<GuiWidget> firstIcon;
    u8 unknown_E0[0x8];
    Ref<GUI> gui_E8;
};
static_assert(sizeof(MultiMainMenuScreen) == 0xEC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct AwardRecord {
    u8 unknown_0[0x14];
    u32 field_14;
    u8 unknown_18[0xC];
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(AwardRecord) == 0x28);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
#pragma pack(pop)
}
