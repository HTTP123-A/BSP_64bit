// xsceneada420e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneada420e {
#pragma pack(push, 1)
struct Node;
struct Object_2;
struct Aabb3;
struct Aabb;
struct Object_5;
struct Vector3f;
struct TerrainGrid;
struct TerrainGridU16;
struct Object_9;
struct TerrainLandscape;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct TerrainU16Block;
struct TerrainBlockU16;
struct SingletonLifetime;
struct Object_19;
struct FoliageSystem;

struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_2 {
    u32 table;
    u8 unknown_4[0x30];
    Ref<Object_2> field_34;
    u8 unknown_38[0x4];
    Ref<Object_2> field_3C;
};
static_assert(sizeof(Object_2) == 0x40);
struct Aabb3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Aabb3) == 0x4);
struct Aabb {
    float lo;
    float field_4;
    float field_8;
    float hi;
};
static_assert(sizeof(Aabb) == 0x10);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct TerrainGrid {
    s32 origin;
    s32 cell;
    Ref<s32> heightScale;
};
static_assert(sizeof(TerrainGrid) == 0xC);
struct TerrainGridU16 {
    s32 field_0;
    s32 field_4;
    Ref<u16> field_8;
};
static_assert(sizeof(TerrainGridU16) == 0xC);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct TerrainLandscape {
    u8 unknown_0[0x30];
    Ref<Object_12> field_30;
    Ref<Object_13> field_34;
    s32 field_38;
    s32 field_3C;
    Ref<Ref<Object_11>> field_40;
    u8 unknown_44[0x18];
    Ref<FoliageSystem> foliageSystem_5C;
    Ref<Object_15> field_60;
    Ref<Object_14> field_64;
};
static_assert(sizeof(TerrainLandscape) == 0x68);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct TerrainU16Block {
    s32 field_0;
    u8 unknown_4[0x34];
    TerrainGridU16 field_38;
};
static_assert(sizeof(TerrainU16Block) == 0x44);
struct TerrainBlockU16 {
    s32 field_0;
    u8 unknown_4[0x34];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(TerrainBlockU16) == 0x44);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_19> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_19 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
#pragma pack(pop)
}
