// xships650b90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships650b90e {
#pragma pack(push, 1)
struct HudSubmarineScreen;
struct GuiWidget;
struct GuiManager;

struct HudSubmarineScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> guiWidget_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(HudSubmarineScreen) == 0x1C);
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
