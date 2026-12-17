#pragma once
#include "../auto/auto_support.h"

namespace game::scene_terrain_float_layer_get_quantized_16 {
#pragma pack(push, 1)
struct TerrainFloatBlock;
struct Object_2;

struct TerrainFloatBlock {
    u8 unknown_0[0x8];
    Ref<Object_2> field_8;
    u8 unknown_C[0x20];
    s32 field_2C;
    u8 unknown_30[0x4];
    Ref<float> field_34;
};
static_assert(sizeof(TerrainFloatBlock) == 0x38);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_2) == 0x18);
#pragma pack(pop)
}
