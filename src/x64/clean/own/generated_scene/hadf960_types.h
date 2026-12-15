#pragma once
#include "../auto/auto_support.h"

namespace game::hadf960 {
#pragma pack(push, 1)
struct TerrainTile;
struct TerrainFloatBlock;
struct Object_3;

struct TerrainTile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TerrainTile) == 0x4);
struct TerrainFloatBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TerrainFloatBlock) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
