// xsounda894e0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda894e0y {
#pragma pack(push, 1)
struct SoundEvent;
struct SoundSystem;
struct Object_3;
struct Object_4;
struct SpatialSoundChannel;
struct Object_6;
struct Vector3f;
struct Object_7;
struct SoundSample;
struct Object_10;
struct Object_11;

struct SoundEvent {
    u8 unknown_0[0x4C];
    Ref<Object_4> sample;
    u8 unknown_50[0x4];
    s32 handle;
    u8 unknown_58[0x10];
    s32 field_68;
};
static_assert(sizeof(SoundEvent) == 0x6C);
struct SoundSystem {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0x40];
    Ref<Object_3> eventGroups;
    u8 unknown_4C[0xF4];
    s32 field_140;
};
static_assert(sizeof(SoundSystem) == 0x144);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x64];
    s32 field_64;
};
static_assert(sizeof(Object_4) == 0x68);
struct SpatialSoundChannel {
    u8 unknown_0[0x14];
    u8 changed;
    u8 stopped;
    u8 unknown_16[0x2];
    s32 updates;
    u8 paused;
    u8 unknown_1D[0x3];
    float pitch;
    u8 unknown_24[0x4];
    float volume24;
    u8 unknown_2C[0xC];
    u8 held;
    u8 unknown_39[0x3];
    float holdTime;
    float level;
    Ref<Object_11> soundClass;
    s32 flag50;
    Ref<SoundSample> sample;
    u8 unknown_50[0x4];
    s32 handle;
    u8 wasSilent;
    u8 silent;
    u8 unknown_5A[0x2];
    float speed;
    float velocity68;
    float field_64;
    s32 position;
    s32 spatialDirty74;
    s32 distanceBand78;
    u8 moved;
    u8 unknown_75[0x3];
    s32 dsp80;
    s32 field_7C;
};
static_assert(sizeof(SpatialSoundChannel) == 0x80);
struct Object_6 {
    u8 unknown_0[0x50];
    float field_50;
    float field_54;
    float field_58;
};
static_assert(sizeof(Object_6) == 0x5C);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    Vector3f field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct SoundSample {
    u8 unknown_0[0x78];
    Ref<Object_10> data;
};
static_assert(sizeof(SoundSample) == 0x7C);
struct Object_10 {
    u8 unknown_0[0x20];
    float field_20;
};
static_assert(sizeof(Object_10) == 0x24);
struct Object_11 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_11) == 0x10);
#pragma pack(pop)
}
