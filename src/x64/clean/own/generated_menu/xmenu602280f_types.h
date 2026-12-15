// xmenu602280f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu602280f {
#pragma pack(push, 1)
struct GuiScroller;
struct HudPauseScreen;
struct GuiWidget;
struct GuiManager;
struct AwardTracker;
struct Object_7;
struct SizedStoragePool;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct HudPauseScreen {
    u8 unknown_0[0xC];
    u32 listListenerVtable;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<GuiWidget> widgets;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> cheatList;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    Ref<GuiWidget> rowTemplate;
    Ref<GuiWidget> guiWidget_48;
    u8 unknown_4C[0x4];
    Ref<GuiWidget> guiWidget_50;
    Ref<GuiWidget> guiWidget_54;
    Ref<GuiWidget> guiWidget_58;
    u8 unknown_5C[0x14];
    Ref<GuiWidget> guiWidget_70;
    Ref<GuiWidget> guiWidget_74;
    Ref<GuiWidget> guiWidget_78;
    Ref<GuiWidget> scrollButton;
    Ref<GuiWidget> scrollThumb;
    float fullThumbHeight;
    float field_88;
    float field_8C;
    float field_90;
    u8 unknown_94[0x8];
    GuiScroller scroller;
    u8 unknown_A0[0x58];
    Ref<GuiWidget> guiWidget_F8;
    Ref<GuiWidget> guiWidget_FC;
    u8 unknown_100[0x4];
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    float field_114;
    float field_118;
};
static_assert(sizeof(HudPauseScreen) == 0x11C);
struct GuiWidget {
    u8 unknown_0[0x78];
    u8 handlesInput;
    u8 unknown_79[0x3];
};
static_assert(sizeof(GuiWidget) == 0x7C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
