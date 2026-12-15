// xnetwork564f60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork564f60e {
#pragma pack(push, 1)
struct Object_2;
struct GuiScroller;
struct LeaderboardsScreen;
struct Object_4;
struct GuiListbox;
struct Object_6;
struct Object_7;
struct Object_8;
struct GuiManager;
struct XenonSystemManager;
struct Object_12;
struct MainMenuCommandBar;
struct MenuPromptScreen;
struct MultiSessionBrowserScreen;
struct Object_16;
struct Bad_alloc_std;
struct Exception_std;
struct SessionRecord;
struct FrontEnd;
struct GuiWidget;
struct Object_22;
struct GuiText;
struct Object_24;

struct Object_2 {
    u8 unknown_0[0x1];
    u8 field_1;
};
static_assert(sizeof(Object_2) == 0x2);
struct GuiScroller {
    s32 field_0;
};
static_assert(sizeof(GuiScroller) == 0x4);
struct LeaderboardsScreen {
    u8 unknown_0[0x4];
    Object_2 field_4;
    u8 unknown_6[0xA];
    Object_2 field_10;
    u8 unknown_12[0xE];
    s32 field_20;
    u8 unknown_24[0x4];
    GuiScroller upperScroller;
    s32 field_2C;
    u8 unknown_30[0x4];
    GuiScroller field_34;
    u8 unknown_38[0x1C];
    s32 field_54;
    u8 unknown_58[0x24];
    u8 field_7C;
    u8 unknown_7D[0x4];
    u8 field_81;
    u8 unknown_82[0x6];
    Ref<GuiListbox> guiListbox_88;
    u8 unknown_8C[0x4];
    Ref<GuiListbox> guiListbox_90;
    Ref<GuiListbox> upperArrows;
    Ref<GuiListbox> guiListbox_98;
    u8 unknown_9C[0x4];
    Ref<GuiListbox> upperThumb;
    u8 unknown_A4[0x8];
    s32 field_AC;
    GuiScroller lowerScroller;
    u8 unknown_B4[0x4];
    Ref<u8> field_B8;
    GuiScroller field_BC;
    u8 unknown_C0[0x1C];
    s32 field_DC;
    u8 unknown_E0[0x24];
    u8 field_104;
    u8 unknown_105[0x4];
    u8 field_109;
    u8 unknown_10A[0x6];
    Ref<GuiListbox> guiListbox_110;
    u8 unknown_114[0x4];
    Ref<GuiListbox> lowerArrows;
    Ref<GuiListbox> lowerList;
    u8 unknown_120[0x4];
    Ref<GuiListbox> lowerThumb;
    Ref<GuiListbox> guiListbox_128;
    u8 unknown_12C[0x8];
    Ref<GuiText> guiText_134;
    u8 unknown_138[0x4];
    Ref<u8> field_13C;
    s32 field_140;
    u8 unknown_144[0x4];
    s32 field_148;
    u8 field_14C;
    u8 unknown_14D[0x3];
    float field_150;
    s32 field_154;
    s32 field_158;
    u8 field_15C;
    u8 unknown_15D[0x3];
    u8 field_160;
    u8 unknown_161[0x3];
    s32 field_164;
    u8 field_168;
    u8 unknown_169[0x3];
};
static_assert(sizeof(LeaderboardsScreen) == 0x16C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct GuiListbox {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x52];
    s32 field_D8;
    u8 unknown_DC[0x14];
    Ref<u8> field_F0;
    u8 unknown_F4[0x10];
    s32 rowCount;
};
static_assert(sizeof(GuiListbox) == 0x108);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x128];
    u8 field_128;
    u8 unknown_129[0x3];
};
static_assert(sizeof(XenonSystemManager) == 0x12C);
struct Object_12 {
    u8 unknown_0[0x58];
    s32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_12) == 0x60);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x24];
    Ref<GuiListbox> sessionPanel;
    u8 unknown_28[0x8];
    Ref<GuiWidget> sessionTab;
    Ref<GuiWidget> otherTab;
    u8 unknown_38[0xC];
    u8 sessionTabOn;
    u8 unknown_45[0x27];
    Ref<GuiWidget> thirdThumb;
    Ref<GuiWidget> thirdArrows;
    Ref<GuiWidget> guiWidget_74;
    u8 unknown_78[0x1C];
    Ref<GuiWidget> guiWidget_94;
    u8 unknown_98[0x4];
    Ref<GuiWidget> firstArrows;
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> secondArrows;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiWidget> secondThumb;
    Ref<GuiWidget> firstThumb;
    u8 unknown_B4[0xC];
    Ref<GuiWidget> guiWidget_C0;
    Ref<GuiWidget> guiWidget_C4;
    Ref<GuiWidget> guiWidget_C8;
    Ref<GuiWidget> sessions;
    u8 unknown_D0[0x4];
    Ref<GuiWidget> guiWidget_D4;
    Ref<GuiWidget> guiWidget_D8;
    Ref<GuiWidget> guiWidget_DC;
    Ref<GuiWidget> rows294;
    Ref<GuiWidget> rows2a4;
    u8 unknown_E8[0x20];
    Ref<GuiWidget> guiWidget_108;
    u8 unknown_10C[0x18];
    s32 field_124;
    u8 unknown_128[0x20];
    u8 field_148;
    u8 unknown_149[0x1B];
    s32 field_164;
    u8 field_168;
    u8 unknown_169[0x1F];
    GuiScroller field_188;
    u8 unknown_18C[0x38];
    u8 field_1C4;
    u8 unknown_1C5[0x5B];
    u8 field_220;
    u8 unknown_221[0x3F];
    float field_260;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x264);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct SessionRecord {
    u8 unknown_0[0x88];
    u32 field_88;
    u32 field_8C;
};
static_assert(sizeof(SessionRecord) == 0x90);
struct FrontEnd {
    u8 unknown_0[0x728];
    u32 field_728;
    u32 field_72C;
};
static_assert(sizeof(FrontEnd) == 0x730);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_22 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_22) == 0x38);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
