#pragma once
#include "../auto/auto_support.h"

namespace game::sound_resource_cache_load_or_clone_provisional {
#pragma pack(push, 1)
struct SoundResourceCacheRecord;
struct SoundResourceCache;
struct Length_error_std;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct SizedStoragePool;
struct VFS;
struct Win32Platform;

struct SoundResourceCacheRecord {
    Ref<Object_4> field_0;
};
static_assert(sizeof(SoundResourceCacheRecord) == 0x4);
struct SoundResourceCache {
    u8 unknown_0[0x4];
    SoundResourceCacheRecord field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(SoundResourceCache) == 0x14);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    Length_error_std field_8;
    Ref<Object_6> field_C;
    u8 unknown_10[0x18];
    s32 field_28;
};
static_assert(sizeof(Object_4) == 0x2C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x18];
    s32 field_1C;
    u8 unknown_20[0xC];
    u32 field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    Ref<Ref<Object_11>> field_0;
    u8 unknown_4[0x28];
    u32 field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_12>> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_14>> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
struct Win32Platform {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Win32Platform) == 0x4);
#pragma pack(pop)
}
