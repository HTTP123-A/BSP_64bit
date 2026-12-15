// xsceneb97560_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb97560 {
#pragma pack(push, 1)
struct Vector14;
struct Object_2;
struct WordArray;
struct Vector0C;
struct GridIndexBuilder;
struct Object_6;
struct Object_7;
struct Object_8;
struct Vector4f;
struct Object_10;
struct OceanCoverageRegionVector;
struct OceanCoverageRegion;
struct TaggedLeaf;
struct WaterSprayObject;
struct Object_15;
struct CoastSegmentVector;
struct CoastPtrVector;
struct Coastline;
struct Node;
struct Object_21;
struct Object_22;

struct Vector14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Vector14) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct WordArray {
    s32 field_0;
};
static_assert(sizeof(WordArray) == 0x4);
struct Vector0C {
    s32 field_0;
};
static_assert(sizeof(Vector0C) == 0x4);
struct GridIndexBuilder {
    s32 words;
    u8 unknown_4[0x4];
    WordArray field_8;
    u8 unknown_C[0x8];
    Vector0C strips;
    u8 unknown_18[0x8];
    Ref<Object_6> field_20;
    Ref<Object_7> field_24;
};
static_assert(sizeof(GridIndexBuilder) == 0x28);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector4f) == 0x10);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct OceanCoverageRegionVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(OceanCoverageRegionVector) == 0xC);
struct OceanCoverageRegion {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanCoverageRegion) == 0x4);
struct TaggedLeaf {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(TaggedLeaf) == 0xC);
struct WaterSprayObject {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Node> node_8;
    Ref<Object_15> field_C;
};
static_assert(sizeof(WaterSprayObject) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct CoastSegmentVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(CoastSegmentVector) == 0xC);
struct CoastPtrVector {
    s32 field_0;
};
static_assert(sizeof(CoastPtrVector) == 0x4);
struct Coastline {
    s32 segments;
    u8 unknown_4[0x4];
    CoastSegmentVector timeBc;
    CoastPtrVector polylines;
    u8 unknown_18[0x8];
    Ref<Object_21> field_20;
    Ref<Object_22> field_24;
    Ref<Node> node_28;
    u8 unknown_2C[0xA0];
    String field_CC;
    String field_D4;
};
static_assert(sizeof(Coastline) == 0xDC);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
