#pragma once
#include "../auto/auto_support.h"

namespace game::ai_function_a079b0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
    float field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    u8 unknown_0[0xC];
    u32 field_C;
    s32 field_10;
    u32 field_14;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_4) == 0x20);
struct Object_5 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
