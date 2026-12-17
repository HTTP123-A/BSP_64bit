#pragma once
#include "../auto/auto_support.h"

namespace game::menu_function_acb550 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Bad_alloc_std;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
