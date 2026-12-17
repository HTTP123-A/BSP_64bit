#pragma once
#include "../auto/auto_support.h"

namespace game::menu_in_game_interface_restore_hud_screen_set {
#pragma pack(push, 1)
struct InGameInterface;
struct Object_2;
struct Object_3;

struct InGameInterface {
    u8 unknown_0[0x40];
    Ref<Object_3> screenConstructed;
    u8 unknown_44[0x10];
    Ref<Object_2> field_54;
};
static_assert(sizeof(InGameInterface) == 0x58);
struct Object_2 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x17];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_2) == 0x20);
struct Object_3 {
    u8 unknown_0[0x1C];
    s32 field_1C;
    u8 unknown_20[0xCC];
    s32 field_EC;
    s32 field_F0;
};
static_assert(sizeof(Object_3) == 0xF4);
#pragma pack(pop)
}
