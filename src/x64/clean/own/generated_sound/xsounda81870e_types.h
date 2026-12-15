// xsounda81870e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda81870e {
#pragma pack(push, 1)
struct SoundSample;
struct Object_2;

struct SoundSample {
    u8 unknown_0[0x78];
    Ref<Object_2> data;
};
static_assert(sizeof(SoundSample) == 0x7C);
struct Object_2 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x8];
    s32 field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
#pragma pack(pop)
}
