// xsounda82c60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda82c60e {
#pragma pack(push, 1)
struct SoundSampleParameters;
struct SoundSamplePointers;
struct SoundSample;
struct Object_5;
struct Object_6;
struct SoundAuxiliaryTree;
struct Object_8;
struct PooledStringList;
struct SoundResourceCacheRecord;
struct SizedStoragePool;
struct Object_12;
struct SoundSampleCache;

struct SoundSampleParameters {
    s32 field_0;
};
static_assert(sizeof(SoundSampleParameters) == 0x4);
struct SoundSamplePointers {
    s32 field_0;
};
static_assert(sizeof(SoundSamplePointers) == 0x4);
struct SoundSample {
    s32 vtable;
    u8 unknown_4[0x40];
    SoundSampleParameters field_44;
    u8 unknown_48[0x8];
    String name;
    String field_58;
    String eventPath;
    Ref<Object_12> field_68;
    SoundSamplePointers field_6C;
    u8 unknown_70[0x8];
    Ref<Object_6> data;
};
static_assert(sizeof(SoundSample) == 0x7C);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    Ref<SoundSample> soundSample_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x20];
    s32 field_28;
};
static_assert(sizeof(Object_6) == 0x2C);
struct SoundAuxiliaryTree {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(SoundAuxiliaryTree) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct PooledStringList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(PooledStringList) == 0x8);
struct SoundResourceCacheRecord {
    s32 field_0;
    s32 field_4;
    PooledStringList field_8;
};
static_assert(sizeof(SoundResourceCacheRecord) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
