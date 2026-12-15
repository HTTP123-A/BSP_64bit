// xnetwork56bda0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork56bda0f {
#pragma pack(push, 1)
struct GuiScroller;
struct MultiSessionBrowserScreen;
struct GuiWidget;
struct GuiManager;
struct Object_6;
struct SizedStoragePool;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0xC];
    u32 field_C;
    u8 unknown_10[0x18];
    Ref<GuiWidget> filterList;
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> sessionTab;
    Ref<GuiWidget> otherTab;
    Ref<GuiWidget> guiWidget_38;
    Ref<GuiWidget> guiWidget_3C;
    Ref<GuiWidget> guiWidget_40;
    Ref<GuiWidget> sessionTabOn;
    Ref<GuiWidget> guiWidget_48;
    Ref<GuiWidget> guiWidget_4C;
    u8 unknown_50[0x28];
    Ref<GuiWidget> guiWidget_78;
    Ref<GuiWidget> guiWidget_7C;
    Ref<GuiWidget> guiWidget_80;
    Ref<GuiWidget> guiWidget_84;
    Ref<GuiWidget> guiWidget_88;
    float field_8C;
    float field_90;
    Ref<GuiWidget> guiWidget_94;
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> firstArrows;
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> secondArrows;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiWidget> secondThumb;
    Ref<GuiWidget> firstThumb;
    Ref<GuiWidget> guiWidget_B4;
    Ref<GuiWidget> guiWidget_B8;
    Ref<GuiWidget> guiWidget_BC;
    u8 unknown_C0[0x10];
    Ref<GuiWidget> count280;
    u8 unknown_D4[0x14];
    Ref<GuiWidget> guiWidget_E8;
    Ref<GuiWidget> guiWidget_EC;
    u8 unknown_F0[0x4];
    Ref<GuiWidget> guiWidget_F4;
    Ref<GuiWidget> guiWidget_F8;
    Ref<GuiWidget> guiWidget_FC;
    Ref<GuiWidget> guiWidget_100;
    u8 unknown_104[0x10];
    Ref<GuiWidget> guiWidget_114;
    Ref<GuiWidget> guiWidget_118;
    u8 unknown_11C[0x4];
    Ref<GuiWidget> firstScroller;
    Ref<GuiWidget> guiWidget_124;
    Ref<GuiWidget> guiWidget_128;
    GuiScroller field_12C;
    u8 unknown_130[0x58];
    GuiScroller field_188;
    u8 unknown_18C[0x58];
    GuiScroller field_1E4;
    u8 unknown_1E8[0xCC];
    Ref<GuiWidget> guiWidget_2B4;
    Ref<GuiWidget> guiWidget_2B8;
    Ref<GuiWidget> guiWidget_2BC;
    Ref<GuiWidget> guiWidget_2C0;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x2C4);
struct GuiWidget {
    u8 unknown_0[0x128];
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    u8 unknown_138[0x11];
    u8 field_149;
    u8 unknown_14A[0x2];
};
static_assert(sizeof(GuiWidget) == 0x14C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
