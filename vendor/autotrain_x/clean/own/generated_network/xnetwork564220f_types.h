// xnetwork564220f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork564220f {
#pragma pack(push, 1)
struct GuiScroller;
struct LeaderboardsScreen;
struct GuiWidget;
struct GuiManager;
struct Object_6;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct LeaderboardsScreen {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x10];
    s32 field_20;
    u8 unknown_24[0xC];
    Ref<GuiWidget> guiWidget_30;
    GuiScroller field_34;
    u8 unknown_38[0x58];
    Ref<GuiWidget> guiWidget_90;
    Ref<GuiWidget> upperArrows;
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiWidget> upperThumb;
    Ref<GuiWidget> guiWidget_A4;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiWidget> guiWidget_AC;
    u8 unknown_B0[0xC];
    GuiScroller field_BC;
    u8 unknown_C0[0x57];
    u8 field_117;
    Ref<GuiWidget> lowerArrows;
    Ref<GuiWidget> lowerList;
    Ref<GuiWidget> guiWidget_120;
    Ref<GuiWidget> lowerThumb;
    Ref<GuiWidget> guiWidget_128;
    Ref<GuiWidget> guiWidget_12C;
    Ref<GuiWidget> guiWidget_130;
    Ref<GuiWidget> guiWidget_134;
    Ref<GuiWidget> guiWidget_138;
    Ref<GuiWidget> guiWidget_13C;
};
static_assert(sizeof(LeaderboardsScreen) == 0x140);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
