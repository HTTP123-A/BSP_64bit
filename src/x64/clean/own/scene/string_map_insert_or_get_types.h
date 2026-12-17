#pragma once
#include "../auto/auto_support.h"

namespace game::scene_string_map_insert_or_get {
#pragma pack(push, 1)
struct StringMap;
struct Object_2;
struct Object_3;

struct StringMap {
    Ref<Object_3> items_0[1];
    u8 unknown_4[0x3FFC];
    s32 field_4000;
};
static_assert(sizeof(StringMap) == 0x4004);
struct Object_2 {
    u32 field_0;
    Ref<u8> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<Object_3> field_10;
    Ref<Object_3> field_14;
};
static_assert(sizeof(Object_3) == 0x18);
#pragma pack(pop)
}
