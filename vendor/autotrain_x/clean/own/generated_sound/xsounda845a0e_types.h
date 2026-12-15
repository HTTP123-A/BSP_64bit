// xsounda845a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda845a0e {
#pragma pack(push, 1)
struct SoundResourceCache;
struct Object_3;
struct SoundResourceCacheRecord;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_8;
struct SoundResource;
struct Object_10;
struct SoundResourceOwner;
struct Object_12;
struct SoundSampleParameters;
struct Object_14;
struct Object_15;
struct Object_16;
struct SoundSystem;

struct SoundResourceCache {
    u32 table;
    Ref<SoundResourceCacheRecord> soundResourceCacheRecord_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(SoundResourceCache) == 0x14);
struct Object_3 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x18];
    Ref<Object_15> field_1C;
    u8 unknown_20[0xC];
    u32 field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
struct SoundResourceCacheRecord {
    u8 unknown_0[0x1];
    char field_1;
    u8 unknown_2[0xA];
    Object_3 field_C;
};
static_assert(sizeof(SoundResourceCacheRecord) == 0x3C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    Object_5 field_8;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_4) == 0x28);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    Ref<SoundResourceCacheRecord> soundResourceCacheRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct SoundResource {
    s32 nativeVtable00;
    u8 unknown_4[0x4];
    Ref<Object_16> field_8;
    s32 field_C;
    s32 field_10;
    String field_14;
    u8 unknown_1C[0xC];
    s32 field_28;
};
static_assert(sizeof(SoundResource) == 0x2C);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    Ref<SoundResource> soundResource_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct SoundResourceOwner {
    s32 nativeVtable00;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Ref<Object_14> field_14;
};
static_assert(sizeof(SoundResourceOwner) == 0x18);
struct Object_12 {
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
    u8 unknown_28[0x8];
    float field_30;
    float field_34;
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_12) == 0x3C);
struct SoundSampleParameters {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SoundSampleParameters) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct SoundSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSystem) == 0x4);
#pragma pack(pop)
}
