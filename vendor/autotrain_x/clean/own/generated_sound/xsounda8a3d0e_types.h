// xsounda8a3d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda8a3d0e {
#pragma pack(push, 1)
struct SpatialSoundChannel;
struct SoundSampleOptions;
struct SoundSampleParameters;
struct Object_2;
struct GuiSound;
struct Object_6;
struct SoundSample;

struct SpatialSoundChannel {
    s32 vtable;
    u8 unknown_4[0x48];
    Ref<SoundSample> sample;
    u8 unknown_50[0x4];
    s32 handle;
    u8 unknown_58[0x28];
    s32 field_80;
};
static_assert(sizeof(SpatialSoundChannel) == 0x84);
struct SoundSampleOptions {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleOptions) == 0x4);
struct SoundSampleParameters {
    s32 field_0;
};
static_assert(sizeof(SoundSampleParameters) == 0x4);
struct Object_2 {
    u32 field_0;
    SoundSampleOptions field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0xB];
    u8 field_24;
    u8 unknown_25[0x1B];
    SoundSampleParameters field_40;
};
static_assert(sizeof(Object_2) == 0x44);
struct GuiSound {
    u8 unknown_0[0xF0];
    Ref<Object_6> field_F0;
};
static_assert(sizeof(GuiSound) == 0xF4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct SoundSample {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSample) == 0x4);
#pragma pack(pop)
}
