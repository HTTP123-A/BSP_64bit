#pragma once
#include "../auto/auto_support.h"

namespace game::menu_function_4d6f30 {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_1;
struct Object_3;
struct Object_4;

struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_1 {
    u8 unknown_0[0x638];
    Length_error_std field_638;
    Ref<Object_3> field_63C;
};
static_assert(sizeof(Object_1) == 0x640);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_4>> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
