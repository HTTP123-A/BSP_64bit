// xsounda7a6b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7a6b0e {
#pragma pack(push, 1)
struct SoundChannel;
struct Object_2;
struct SoundSample;

struct SoundChannel {
    u8 unknown_0[0x4C];
    Ref<SoundSample> sample;
    u8 unknown_50[0x4];
    s32 handle;
};
static_assert(sizeof(SoundChannel) == 0x58);
struct Object_2 {
    s32 field_0;
    double field_4;
};
static_assert(sizeof(Object_2) == 0xC);
struct SoundSample {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSample) == 0x4);
#pragma pack(pop)
}
