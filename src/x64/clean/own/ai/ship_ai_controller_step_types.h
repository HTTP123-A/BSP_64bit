#pragma once
#include "../auto/auto_support.h"

namespace game::ai_ship_ai_controller_step {
#pragma pack(push, 1)
struct ShipAi;
struct Object_2;
struct Object_3;

struct ShipAi {
    u8 unknown_0[0xB00];
    Ref<Object_2> field_B00;
    u8 unknown_B04[0x10];
    float field_B14;
    float field_B18;
    u8 unknown_B1C[0x1748];
    Ref<Object_3> field_2264;
};
static_assert(sizeof(ShipAi) == 0x2268);
struct Object_2 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x3];
    u8 field_61;
    u8 unknown_62[0x2];
};
static_assert(sizeof(Object_2) == 0x64);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
