#pragma once
#include "../auto/auto_support.h"

namespace game::camera_input_movie_camera_fixed_driver {
#pragma pack(push, 1)
struct Object_2;
struct BSP;
struct Object_3;

struct Object_2 {
    u32 table;
};
static_assert(sizeof(Object_2) == 0x4);
struct BSP {
    u8 unknown_0[0x170];
    Object_2 field_170;
    u8 unknown_174[0x3C8];
    float field_53C;
};
static_assert(sizeof(BSP) == 0x540);
struct Object_3 {
    u8 unknown_0[0x634];
    u8 field_634;
    u8 unknown_635[0x1BB7];
    float field_21EC;
};
static_assert(sizeof(Object_3) == 0x21F0);
#pragma pack(pop)
}
