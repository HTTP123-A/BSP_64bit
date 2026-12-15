// xrenderb72a70y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb72a70y {
#pragma pack(push, 1)
struct D3D9LogicalVertexStream;
struct Object_2;
struct Object_3;
struct Object_4;
struct Geometry;
struct StructuredNode;
struct DrawSection;
struct Object_9;

struct D3D9LogicalVertexStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9LogicalVertexStream) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_4) == 0xD0);
struct Geometry {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(Geometry) == 0x64);
struct StructuredNode {
    Ref<StructuredNode> streams;
    u8 unknown_4[0x10];
    s32 field_14;
};
static_assert(sizeof(StructuredNode) == 0x18);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
    u8 unknown_1C[0x30];
    s32 vertexStreamCount;
};
static_assert(sizeof(DrawSection) == 0x50);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
#pragma pack(pop)
}
