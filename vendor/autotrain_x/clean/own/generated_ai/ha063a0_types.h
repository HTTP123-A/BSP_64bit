#pragma once
#include "../auto/auto_support.h"

namespace game::ha063a0 {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Length_error_std) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
    u8 unknown_4[0x4];
    Ref<Object_3> field_8;
    u32 field_C;
    u8 unknown_10[0x11];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_3) == 0x24);
struct Object_4 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    Ref<Object_3> field_4;
    Ref<void> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
