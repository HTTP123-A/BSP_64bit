#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_binoculars_step_input_axes {
#pragma pack(push, 1)
struct HudBinoculars;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct HudBinoculars {
    float zoom;
};
static_assert(sizeof(HudBinoculars) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x15E4];
    float field_15E4;
    u8 unknown_15E8[0x143C];
    float field_2A24;
};
static_assert(sizeof(Object_3) == 0x2A28);
struct Object_4 {
    u8 unknown_0[0x84];
    Ref<Object_5> field_84;
};
static_assert(sizeof(Object_4) == 0x88);
struct Object_5 {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3];
    Ref<Object_6> field_20;
};
static_assert(sizeof(Object_5) == 0x24);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
