// xscript79dd10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript79dd10e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct GoAroundModifier;

struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct GoAroundModifier {
    s32 owner4;
    s32 radiusLinear8;
    float thetaLinearC;
    float rhoLinear10;
    float field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(GoAroundModifier) == 0x64);
#pragma pack(pop)
}
