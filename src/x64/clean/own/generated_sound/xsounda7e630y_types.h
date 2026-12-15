// xsounda7e630y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda7e630y {
#pragma pack(push, 1)
struct SoundEntryArray;
struct Matrix;
struct Object_3;
struct Object_5;
struct SoundSystem;
struct Object_6;
struct Timestamp;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct SoundSampleParameters;
struct SoundSample;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;

struct SoundEntryArray {
    Ref<Object_6> field_0;
    s32 field_4;
};
static_assert(sizeof(SoundEntryArray) == 0x8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_3 {
    u8 unknown_0[0x14];
    float field_14;
    float field_18;
    float field_1C;
    Matrix field_20;
    u8 unknown_24[0xC];
    float field_30;
    float field_34;
    float field_38;
    u8 unknown_3C[0x4];
    float field_40;
    float field_44;
    float field_48;
    u8 unknown_4C[0x4];
    float field_50;
    float field_54;
    float field_58;
};
static_assert(sizeof(Object_3) == 0x5C);
struct Object_5 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct SoundSystem {
    u8 unknown_0[0x44];
    s32 fmodSystem;
    Ref<Object_12> eventGroups;
    u8 unknown_4C[0x1D];
    u8 field_69;
    u8 unknown_6A[0x22];
    SoundEntryArray field_8C;
    u8 unknown_94[0x10];
    Object_3 listeners;
    u8 unknown_100[0x18];
    Object_5 field_118;
    u8 unknown_128[0x3C];
    s32 field_164;
    s32 field_168;
};
static_assert(sizeof(SoundSystem) == 0x16C);
struct Object_6 {
    Ref<Object_13> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Timestamp {
    u32 field_0;
};
static_assert(sizeof(Timestamp) == 0x4);
struct Object_7 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    s32 field_2C;
    s32 field_30;
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x4];
    Timestamp field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Object_9 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x34];
    u8 field_50;
    u8 unknown_51[0x3];
};
static_assert(sizeof(Object_13) == 0x54);
struct SoundSampleParameters {
    Ref<Object_19> field_0;
};
static_assert(sizeof(SoundSampleParameters) == 0x4);
struct SoundSample {
    u8 unknown_0[0x44];
    SoundSampleParameters field_44;
    u8 unknown_48[0x1C];
    s32 field_64;
};
static_assert(sizeof(SoundSample) == 0x68);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x48];
    Ref<Object_18> field_48;
};
static_assert(sizeof(Object_17) == 0x4C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
#pragma pack(pop)
}
