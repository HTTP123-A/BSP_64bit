#pragma once
#include "../auto/auto_support.h"

namespace game::menu_in_game_interface_back_out_one_overlay_level {
#pragma pack(push, 1)
struct InGameInterface;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct HudBinoculars;

struct InGameInterface {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
    u8 unknown_50[0x4];
    Ref<Object_5> field_54;
    u8 unknown_58[0x64];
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
struct Object_5 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_5) == 0x8);
struct HudBinoculars {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinoculars) == 0x4);
#pragma pack(pop)
}
