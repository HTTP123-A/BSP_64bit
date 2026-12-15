// xsounda818d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda818d0e {
#pragma pack(push, 1)
struct SoundSample;
struct Object_2;
struct SoundResource;
struct Object_4;
struct Object_5;
struct Object_6;
struct SoundSampleParameters;
struct SoundSampleDescriptor;
struct Object_10;
struct Object_9;
struct Object_12;
struct SoundSampleCache;
struct Object_13;
struct Object_14;

struct SoundSample {
    u8 unknown_0[0x78];
    Ref<Object_2> data;
};
static_assert(sizeof(SoundSample) == 0x7C);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct SoundResource {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0xC];
    s32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(SoundResource) == 0x2C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x48];
    Ref<Object_6> field_48;
};
static_assert(sizeof(Object_5) == 0x4C);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct SoundSampleParameters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleParameters) == 0x4);
struct SoundSampleDescriptor {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 field_14;
    u8 field_15;
    u8 field_16;
    u8 unknown_17[0x1];
    float field_18;
    float field_1C;
    u8 field_20;
    u8 field_21;
    u8 field_22;
    u8 unknown_23[0x1];
    s32 field_24;
    s32 field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
    SoundSampleParameters field_3C;
};
static_assert(sizeof(SoundSampleDescriptor) == 0x40);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_9 {
    s32 field_0;
    float field_4;
    u8 unknown_8[0x34];
    u8 items_3C[1];
    u8 unknown_3D[0x3];
};
static_assert(sizeof(Object_9) == 0x40);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct SoundSampleCache {
    u8 unknown_0[0x4];
    Object_12 field_4;
};
static_assert(sizeof(SoundSampleCache) == 0xC);
struct Object_13 {
    Ref<Object_12> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(Object_14) == 0x18);
#pragma pack(pop)
}
