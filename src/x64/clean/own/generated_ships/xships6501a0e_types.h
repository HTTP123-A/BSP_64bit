// xships6501a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6501a0e {
#pragma pack(push, 1)
struct HudSubmarineScreen;
struct SubmarineCamera;
struct GuiManager;
struct Object_4;

struct HudSubmarineScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0xC];
    Ref<Object_4> field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(HudSubmarineScreen) == 0x24);
struct SubmarineCamera {
    s32 pose;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x148];
    s32 field_170;
    u8 unknown_174[0x291];
    u8 field_405;
    u8 unknown_406[0x2];
};
static_assert(sizeof(SubmarineCamera) == 0x408);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
