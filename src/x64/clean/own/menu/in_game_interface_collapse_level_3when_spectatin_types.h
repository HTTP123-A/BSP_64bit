#pragma once
#include "../auto/auto_support.h"

namespace game::menu_in_game_interface_collapse_level_3when_spectatin {
#pragma pack(push, 1)
struct InGameInterface;
struct Object_2;
struct Object_3;
struct Object_4;

struct InGameInterface {
    u8 unknown_0[0xBC];
    Ref<Object_4> field_BC;
};
static_assert(sizeof(InGameInterface) == 0xC0);
struct Object_2 {
    u8 unknown_0[0xBC];
    Ref<Object_3> field_BC;
};
static_assert(sizeof(Object_2) == 0xC0);
struct Object_3 {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(Object_3) == 0x34);
struct Object_4 {
    u8 unknown_0[0xA];
    u8 field_A;
    u8 unknown_B[0x1];
};
static_assert(sizeof(Object_4) == 0xC);
#pragma pack(pop)
}
