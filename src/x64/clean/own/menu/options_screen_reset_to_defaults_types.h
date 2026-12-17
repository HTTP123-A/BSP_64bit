#pragma once
#include "../auto/auto_support.h"

namespace game::menu_options_screen_reset_to_defaults {
#pragma pack(push, 1)
struct Object_2;
struct OptionsScreen;
struct XenonSystemManager;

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
struct OptionsScreen {
    u8 unknown_0[0x10];
    Object_2 field_10;
    u8 unknown_2C[0x1C];
    u16 field_48;
    u16 field_4A;
    u16 field_4C;
    u8 unknown_4E[0x62];
    u32 field_B0;
    u8 unknown_B4[0x1B0];
    u8 field_264;
    u8 unknown_265[0x3];
};
static_assert(sizeof(OptionsScreen) == 0x268);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
