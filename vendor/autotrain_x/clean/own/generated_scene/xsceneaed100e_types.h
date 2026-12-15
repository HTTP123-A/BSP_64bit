// xsceneaed100e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneaed100e {
#pragma pack(push, 1)
struct TerrainGridU8;
struct TerrainGridF32;
struct Object_3;
struct TerrainFloatBlock;
struct TerrainBlock;
struct Object_6;

struct TerrainGridU8 {
    s32 field_0;
    s32 field_4;
    Ref<u8> field_8;
};
static_assert(sizeof(TerrainGridU8) == 0xC);
struct TerrainGridF32 {
    s32 field_0;
    s32 field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(TerrainGridF32) == 0xC);
struct Object_3 {
    float items_0[1];
    u32 field_4;
    float items_8[1];
    float items_C[1];
};
static_assert(sizeof(Object_3) == 0x10);
struct TerrainFloatBlock {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    u8 unknown_10[0x10];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    TerrainGridF32 field_2C;
};
static_assert(sizeof(TerrainFloatBlock) == 0x38);
struct TerrainBlock {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    TerrainGridU8 field_20;
};
static_assert(sizeof(TerrainBlock) == 0x2C);
struct Object_6 {
    u8 unknown_0[0x3];
    u8 field_3;
    Ref<TerrainBlock> terrainBlock_4;
};
static_assert(sizeof(Object_6) == 0x8);
#pragma pack(pop)
}
