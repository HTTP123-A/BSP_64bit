#pragma once
#include "../auto/auto_support.h"

namespace game::menu_control_binding_screen_open_virtual_keyboard {
#pragma pack(push, 1)
struct Object_2;
struct ControlBindingScreen;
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
struct ControlBindingScreen {
    u8 unknown_0[0x44];
    Object_2 field_44;
    u32 field_60;
    u8 unknown_64[0x80];
    u8 field_E4;
    u8 unknown_E5[0x1];
    u16 field_E6;
};
static_assert(sizeof(ControlBindingScreen) == 0xE8);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
