// xscene418140e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene418140e {
#pragma pack(push, 1)
struct Object_1;
struct CharacterString;
struct Logic_error_std;
struct Object_5;
struct TerrainGridLayer;
struct Object_6;
struct AutoTest;
struct StringBuilder;
struct Entity;
struct SpatialIndex;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct TerrainGridLayer {
    s32 vtable;
    float halfExtent;
    s32 dimension;
    float cellSize;
    float fileScalar;
    float slopeLimit;
    Object_5 grid;
    s32 gridEnd;
};
static_assert(sizeof(TerrainGridLayer) == 0x28);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct AutoTest {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    u16 field_14;
    u8 field_16;
    u8 unknown_17[0x1];
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(AutoTest) == 0x2C);
struct StringBuilder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringBuilder) == 0x4);
struct Entity {
    u8 unknown_0[0xC4];
    s32 scriptKind;
};
static_assert(sizeof(Entity) == 0xC8);
struct SpatialIndex {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x78];
    s32 looseCount;
    u32 cellHead;
    u8 unknown_88[0x15F8C];
    s32 rootListHead;
};
static_assert(sizeof(SpatialIndex) == 0x16018);
#pragma pack(pop)
}
