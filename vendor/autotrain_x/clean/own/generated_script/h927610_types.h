#pragma once
#include "../auto/auto_support.h"

namespace game::h927610 {
#pragma pack(push, 1)
struct BSP;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct BSP {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BSP) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    s32 field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<BSP> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_5>> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
