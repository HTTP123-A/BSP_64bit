#pragma once
#include "../auto/auto_support.h"

namespace game::ai_ship_ai_obstacle_node_choose_passing_side {
#pragma pack(push, 1)
struct ShipAi;
struct Object_3;
struct Object_2;
struct Object_4;
struct Object_6;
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
    u8 unknown_69[0x3];
};
static_assert(sizeof(ShipAi) == 0x6C);
struct Object_3 {
    u8 unknown_0[0x3];
    float field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    Object_6 items_0[4];
};
static_assert(sizeof(Object_5) == 0x20);
#pragma pack(pop)
}
