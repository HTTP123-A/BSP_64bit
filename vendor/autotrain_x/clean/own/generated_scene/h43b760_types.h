#pragma once
#include "../auto/auto_support.h"

namespace game::h43b760 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u32 field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
