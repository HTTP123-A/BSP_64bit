#pragma once
#include "../auto/auto_support.h"

namespace game::ai_ship_ai_obstacle_node_edge_ray_clip {
#pragma pack(push, 1)
struct ShipAi;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct ShipAi {
    u8 unknown_0[0x68];
    u8 field_68;
    u8 field_69;
    u8 unknown_6A[0x2];
};
static_assert(sizeof(ShipAi) == 0x6C);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
#pragma pack(pop)
}
