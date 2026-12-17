#pragma once
#include "../auto/auto_support.h"

namespace game::ai_ship_ai_obstacle_node_clip_arc {
#pragma pack(push, 1)
struct ShipAi;
struct Geometry;
struct Object_3;
struct Object_4;
struct Object_5;

struct ShipAi {
    u8 unknown_0[0x44];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    u8 unknown_64[0x4];
    u8 field_68;
    u8 field_69;
    u8 unknown_6A[0x2];
};
static_assert(sizeof(ShipAi) == 0x6C);
struct Geometry {
    float field_0;
    float field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x10];
    u8 items_10[4];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
