// xsounda7a570y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7a570y {
#pragma pack(push, 1)
struct SoundChannel;
struct Object_2;
struct Object_3;
struct Object_4;
struct SoundSample;
struct Object_6;
struct Object_7;

struct SoundChannel {
    u8 unknown_0[0x14];
    u8 changed;
    u8 stopped;
    u8 unknown_16[0x2];
    s32 updates;
    u8 paused;
    u8 unknown_1D[0x3];
    float pitch;
    u8 unknown_24[0x14];
    u8 held;
    u8 unknown_39[0x3];
    float holdTime;
    float level;
    Ref<Object_7> soundClass;
    u8 unknown_48[0x4];
    Ref<SoundSample> sample;
    u8 unknown_50[0x1];
    u8 stopRequested;
    u8 unknown_52[0x2];
    s32 handle;
    u8 wasSilent;
    u8 silent;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(SoundChannel) == 0x5C);
struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x1D];
    u8 field_21;
    u8 field_22;
    u8 unknown_23[0x1];
};
static_assert(sizeof(Object_2) == 0x24);
struct Object_3 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct SoundSample {
    u8 unknown_0[0x78];
    Ref<Object_6> data;
};
static_assert(sizeof(SoundSample) == 0x7C);
struct Object_6 {
    u8 unknown_0[0x20];
    float field_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct Object_7 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_7) == 0x10);
#pragma pack(pop)
}
