// xsound93fd00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound93fd00e {
#pragma pack(push, 1)
struct SoundSampleParameters;
struct Object_2;
struct Object_3;
struct Object_4;
struct SoundSampleOptions;

struct SoundSampleParameters {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundSampleParameters) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct SoundSampleOptions {
    u8 unknown_0[0x3C];
    SoundSampleParameters field_3C;
};
static_assert(sizeof(SoundSampleOptions) == 0x48);
#pragma pack(pop)
}
