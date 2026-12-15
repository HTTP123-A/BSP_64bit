// xmenu67b390_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu67b390 {
#pragma pack(push, 1)
struct FrontEndScreen;
struct HudCommonOverlayScreen;
struct HudCursorScreen;
struct GuiManager;
struct PressStartScreen;
struct UnitLibraryScreen;
struct Object_8;
struct GuiWidget;

struct FrontEndScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndScreen) == 0x4);
struct HudCommonOverlayScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCommonOverlayScreen) == 0x4);
struct HudCursorScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    Ref<GuiWidget> page;
    s32 buffers;
};
static_assert(sizeof(HudCursorScreen) == 0x10);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct PressStartScreen {
    u8 unknown_0[0x8];
    u32 promptElement;
};
static_assert(sizeof(PressStartScreen) == 0xC);
struct UnitLibraryScreen {
    u8 unknown_0[0x6C];
    u32 page;
};
static_assert(sizeof(UnitLibraryScreen) == 0x70);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
