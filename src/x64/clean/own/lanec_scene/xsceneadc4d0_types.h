// xsceneadc4d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneadc4d0 {
#pragma pack(push, 1)
struct TerrainVisibilityGroup;
struct Vector3f;
struct Object_3;
struct Object_4;
struct TerrainU8Block;
struct TerrainTile;
struct StreamWriter;
struct Object_8;
struct Object_10;
struct Object_11;
struct Object_12;

struct TerrainVisibilityGroup {
    s32 field_0;
    u8 unknown_4[0x34];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(TerrainVisibilityGroup) == 0x44);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct TerrainU8Block {
    s32 field_0;
    u8 unknown_4[0x28];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(TerrainU8Block) == 0x44);
struct TerrainTile {
    s32 field_0;
    u8 unknown_4[0x34];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(TerrainTile) == 0x44);
struct StreamWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamWriter) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    String field_4;
    String field_C;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_10 {
    Ref<StreamWriter> streamWriter_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 field_0;
};
static_assert(sizeof(Object_11) == 0x1);
struct Object_12 {
    u8 field_0;
};
static_assert(sizeof(Object_12) == 0x1);
#pragma pack(pop)
}
