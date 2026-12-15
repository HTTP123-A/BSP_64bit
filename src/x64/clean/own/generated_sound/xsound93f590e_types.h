// xsound93f590e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsound93f590e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_2;
struct Object_4;
struct SoundSampleParameters;
struct Object_6;
struct Object_7;

struct Object_1 {
    Ref<Object_2> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_4 {
    u8 unknown_0[0x4];
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct SoundSampleParameters {
    Ref<Object_6> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundSampleParameters) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
#pragma pack(pop)
}
