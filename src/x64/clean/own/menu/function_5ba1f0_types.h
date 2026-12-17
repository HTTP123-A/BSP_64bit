#pragma once
#include "../auto/auto_support.h"

namespace game::menu_function_5ba1f0 {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
