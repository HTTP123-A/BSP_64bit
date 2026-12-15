// xmenu4fe870f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu4fe870f {
#pragma pack(push, 1)
struct GuiScroller;
struct TacticalLibraryScreen;
struct GuiListbox;
struct GuiWidget;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0x64];
    u32 field_64;
    u32 widgetHandler;
    u8 unknown_6C[0x3C];
    Ref<GuiListbox> guiListbox_A8;
    u8 unknown_AC[0x10];
    Ref<GuiListbox> guiListbox_BC;
    Ref<GuiListbox> guiListbox_C0;
    Ref<GuiListbox> guiListbox_C4;
    Ref<GuiListbox> guiListbox_C8;
    GuiScroller scroller;
    u8 unknown_D0[0x58];
    Ref<GuiListbox> guiListbox_128;
    Ref<GuiListbox> guiListbox_12C;
    Ref<GuiListbox> guiListbox_130;
    u8 unknown_134[0x3A8];
    Ref<GuiWidget> pages;
    Ref<GuiWidget> guiWidget_4E0;
    Ref<GuiWidget> guiWidget_4E4;
    Ref<GuiListbox> guiListbox_4E8;
    Ref<GuiListbox> guiListbox_4EC;
    Ref<GuiListbox> guiListbox_4F0;
    Ref<GuiListbox> guiListbox_4F4;
    Ref<GuiListbox> guiListbox_4F8;
    Ref<GuiListbox> guiListbox_4FC;
    Ref<GuiListbox> guiListbox_500;
    Ref<GuiListbox> guiListbox_504;
    u8 unknown_508[0xC];
    Ref<GuiListbox> guiListbox_514;
    Ref<GuiListbox> guiListbox_518;
    u8 unknown_51C[0x50];
    Ref<GuiListbox> guiListbox_56C;
    Ref<GuiListbox> guiListbox_570;
    Ref<GuiListbox> buttons;
    Ref<GuiListbox> guiListbox_578;
    u8 unknown_57C[0x30];
    Ref<GuiListbox> guiListbox_5AC;
    u8 unknown_5B0[0x8];
    Ref<GuiListbox> scrollButtons;
    Ref<GuiListbox> guiListbox_5BC;
    Ref<GuiListbox> scrollThumb;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5C4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
