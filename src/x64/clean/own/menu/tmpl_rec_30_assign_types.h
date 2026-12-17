#pragma once
#include "../auto/auto_support.h"

namespace game::menu_tmpl_rec_30_assign {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_1 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    String field_1C;
    Ref<Object_4> field_24;
    Ref<Object_5> field_28;
    Ref<Object_6> field_2C;
};
static_assert(sizeof(Object_1) == 0x30);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0xB];
    Ref<Object_4> field_24;
    Ref<Object_5> field_28;
    Ref<Object_6> field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
