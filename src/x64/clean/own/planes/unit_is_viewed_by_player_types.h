#pragma once
#include "../auto/auto_support.h"

namespace game::planes_unit_is_viewed_by_player {
#pragma pack(push, 1)
struct Unit;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Unit {
    u8 unknown_0[0x9D4];
    Ref<Unit> squadron;
};
static_assert(sizeof(Unit) == 0x9D8);
struct Object_2 {
    u8 unknown_0[0x98];
    Ref<Object_4> field_98;
    Ref<Object_3> field_9C;
};
static_assert(sizeof(Object_2) == 0xA0);
struct Object_3 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x1ED4];
    Ref<Object_6> field_1ED4;
};
static_assert(sizeof(Object_5) == 0x1ED8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
