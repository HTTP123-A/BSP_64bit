// xcamera_and_input5512d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input5512d0e {
#pragma pack(push, 1)
struct IdleCameraShotVector;
struct Object_2;
struct CharacterString;
struct Logic_error_std;
struct Object_5;
struct MovCam;

struct IdleCameraShotVector {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(IdleCameraShotVector) == 0x10);
struct Object_2 {
    Ref<IdleCameraShotVector> idleCameraShotVector_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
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
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct MovCam {
    u8 unknown_0[0x34];
    float viktorAngles488;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float deviationFactor;
    float field_58;
    float field_5C;
    float field_60;
};
static_assert(sizeof(MovCam) == 0x64);
#pragma pack(pop)
}
