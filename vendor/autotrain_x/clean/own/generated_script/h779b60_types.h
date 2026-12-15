#pragma once
#include "../auto/auto_support.h"

namespace game::h779b60 {
#pragma pack(push, 1)
struct Unit;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Unit {
    u8 unknown_0[0x1AC];
    s32 controllingPlayer;
};
static_assert(sizeof(Unit) == 0x1B0);
struct Object_2 {
    u8 unknown_0[0x18CC];
    Ref<Object_5> items_18CC[1];
    u8 unknown_18D0[0x714];
    s32 field_1FE4;
};
static_assert(sizeof(Object_2) == 0x1FE8);
struct Object_3 {
    u8 unknown_0[0x54];
    Ref<Object_4> field_54;
};
static_assert(sizeof(Object_3) == 0x58);
struct Object_4 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(Object_5) == 0xCC);
#pragma pack(pop)
}
