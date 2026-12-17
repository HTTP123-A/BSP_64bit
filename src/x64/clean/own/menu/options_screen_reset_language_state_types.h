#pragma once
#include "../auto/auto_support.h"

namespace game::menu_options_screen_reset_language_state {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct OptionsScreen;
struct Object_4;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Object_3 {
    u16 field_0;
};
static_assert(sizeof(Object_3) == 0x2);
struct OptionsScreen {
    u8 unknown_0[0x2C];
    Object_2 field_2C;
    Object_3 field_48;
    u8 unknown_4A[0x26];
    s32 field_70;
    u8 unknown_74[0x1F1];
    u8 field_265;
    u8 unknown_266[0x6];
    s32 field_26C;
};
static_assert(sizeof(OptionsScreen) == 0x270);
struct Object_4 {
    u16 field_0;
    Ref<Object_3> field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
