#pragma once
#include "../auto/auto_support.h"

namespace game::hadfd70 {
#pragma pack(push, 1)
struct TerrainTile;
struct TerrainU16Block;

struct TerrainTile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TerrainTile) == 0x4);
struct TerrainU16Block {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(TerrainU16Block) == 0x10);
#pragma pack(pop)
}
