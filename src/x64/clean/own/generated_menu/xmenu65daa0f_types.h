// xmenu65daa0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu65daa0f {
#pragma pack(push, 1)
struct HudSupportManagerScreen;
struct GuiWidget;
struct GuiManager;

struct HudSupportManagerScreen {
    u8 unknown_0[0x78];
    Ref<GuiWidget> guiWidget_78;
    u8 unknown_7C[0x70];
    Ref<GuiWidget> guiWidget_EC;
    Ref<GuiWidget> guiWidget_F0;
    Ref<GuiWidget> guiWidget_F4;
    Ref<GuiWidget> guiWidget_F8;
    Ref<GuiWidget> guiWidget_FC;
    Ref<GuiWidget> guiWidget_100;
    Ref<GuiWidget> guiWidget_104;
    u8 unknown_108[0x20];
    Ref<GuiWidget> guiWidget_128;
    Ref<GuiWidget> guiWidget_12C;
    Ref<GuiWidget> guiWidget_130;
    Ref<GuiWidget> guiWidget_134;
    Ref<GuiWidget> guiWidget_138;
    u8 unknown_13C[0x1C];
    Ref<GuiWidget> guiWidget_158;
    u8 unknown_15C[0x10];
    Ref<GuiWidget> panel;
    Ref<GuiWidget> guiWidget_170;
    u8 unknown_174[0x4];
    Ref<GuiWidget> guiWidget_178;
    u8 unknown_17C[0x4];
    Ref<GuiWidget> shadow;
    Ref<GuiWidget> guiWidget_184;
    Ref<GuiWidget> frame;
    Ref<GuiWidget> guiWidget_18C;
    Ref<GuiWidget> guiWidget_190;
    u8 unknown_194[0x14];
    Ref<GuiWidget> text;
    u8 unknown_1AC[0x4];
    Ref<GuiWidget> guiWidget_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    Ref<GuiWidget> guiWidget_1C0;
    Ref<GuiWidget> guiWidget_1C4;
    Ref<GuiWidget> guiWidget_1C8;
    Ref<GuiWidget> guiWidget_1CC;
    u8 unknown_1D0[0x8];
    Ref<GuiWidget> guiWidget_1D8;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x1DC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
#pragma pack(pop)
}
