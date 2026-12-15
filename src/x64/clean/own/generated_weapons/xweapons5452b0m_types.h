// xweapons5452b0m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons5452b0m {
#pragma pack(push, 1)
struct HudWeaponGroupScreen;
struct CameraMover;
struct GuiScroller;
struct MultiSessionBrowserScreen;
struct GuiWidget;
struct Object_6;
struct Object_7;

struct HudWeaponGroupScreen {
    u8 unknown_0[0x2C];
    Ref<CameraMover> cameraMover_2C;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x30);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiSessionBrowserScreen {
    u8 unknown_0[0x94];
    Ref<GuiWidget> guiWidget_94;
    u8 unknown_98[0xC];
    Ref<GuiWidget> secondArrows;
    u8 unknown_A8[0x18];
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
    u8 unknown_E8[0x3C];
    s32 field_124;
    u8 unknown_128[0x60];
    GuiScroller field_188;
    u8 unknown_18C[0xD4];
    float field_260;
};
static_assert(sizeof(MultiSessionBrowserScreen) == 0x264);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_6 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_6) == 0x38);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
#pragma pack(pop)
}
