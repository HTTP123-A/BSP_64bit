#pragma once
#include "../auto/auto_support.h"

namespace game::ha82c00 {
#pragma pack(push, 1)
struct Object_2;
struct SoundSampleCache;
struct Object_3;
struct Object_4;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct SoundSampleCache {
    u8 unknown_0[0x4];
    Object_2 field_4;
};
static_assert(sizeof(SoundSampleCache) == 0xC);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
};
static_assert(sizeof(Object_4) == 0x4);
#pragma pack(pop)
}
