#pragma once
#include "../auto/auto_support.h"

namespace game::menu_options_screen_refresh_game_rows {
#pragma pack(push, 1)
struct Settings;
struct OptionsScreen;
struct ControlBindingScreen;

struct Settings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Settings) == 0x4);
struct OptionsScreen {
    u8 unknown_0[0x88];
    s32 list;
    u8 unknown_8C[0x4C];
    Settings field_D8;
    u8 unknown_DC[0x5];
    u8 field_E1;
    u8 unknown_E2[0x2];
    s32 field_E4;
    u8 field_E8;
    u8 unknown_E9[0x39];
    u8 field_122;
    u8 unknown_123[0x31];
    u8 field_154;
    u8 unknown_155[0x3];
    float field_158;
    u8 unknown_15C[0x2E];
    u8 field_18A;
    u8 unknown_18B[0x1];
};
static_assert(sizeof(OptionsScreen) == 0x18C);
struct ControlBindingScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ControlBindingScreen) == 0x4);
#pragma pack(pop)
}
