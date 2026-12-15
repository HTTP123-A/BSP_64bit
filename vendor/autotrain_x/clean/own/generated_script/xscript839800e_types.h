// xscript839800e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript839800e {
#pragma pack(push, 1)
struct SettingsRecord30;

struct SettingsRecord30 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(SettingsRecord30) == 0x30);
#pragma pack(pop)
}
