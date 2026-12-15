#pragma once
#include "../auto/auto_support.h"

namespace game::hc386e0 {
#pragma pack(push, 1)
struct ConvexMeshShape_Dyn;
struct Object_2;

struct ConvexMeshShape_Dyn {
    u8 unknown_0[0x210];
    s32 field_210;
};
static_assert(sizeof(ConvexMeshShape_Dyn) == 0x214);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_2) == 0x30);
#pragma pack(pop)
}
