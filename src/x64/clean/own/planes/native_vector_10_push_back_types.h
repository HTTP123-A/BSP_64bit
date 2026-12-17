#pragma once
#include "../auto/auto_support.h"

namespace game::planes_native_vector_10_push_back {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_5;

struct Object_1 {
    Ref<Object_3> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_3 {
    Object_4 items_0[1];
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
#pragma pack(pop)
}
