// xscene4180a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4180a0 {
#pragma pack(push, 1)
struct TerrainGridLayer;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct TerrainGrid;
struct Object_11;
struct Object_12;
struct BitCursor;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Bad_alloc_std;
struct CameraMover;

struct TerrainGridLayer {
    u8 unknown_0[0x4];
    float halfExtent;
    s32 dimension;
    float cellSize;
    s32 fileScalar;
    s32 slopeLimit;
    u8 unknown_18[0x4];
    s32 gridFirst;
};
static_assert(sizeof(TerrainGridLayer) == 0x20);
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
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct TerrainGrid {
    u8 unknown_0[0x8];
    Ref<Object_11> heightScale;
    s32 size;
};
static_assert(sizeof(TerrainGrid) == 0x10);
struct Object_11 {
    Ref<Object_11> field_0;
    u8 unknown_4[0x4];
    Ref<TerrainGridLayer> terrainGridLayer_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u32 field_A;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u32 field_A;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_27 {
    s32 field_0;
    s32 field_4;
    u16 field_8;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_27) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct CameraMover {
    u8 unknown_0[0x170];
    u32 field_170;
};
static_assert(sizeof(CameraMover) == 0x174);
#pragma pack(pop)
}
