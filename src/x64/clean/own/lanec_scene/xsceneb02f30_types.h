// xsceneb02f30_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb02f30 {
#pragma pack(push, 1)
struct SphereEmissionDefinition;
struct Object_2;
struct Matrix;
struct Object_4;
struct Node;
struct ConeEmissionDefinition;
struct Object_7;
struct Object_8;

struct SphereEmissionDefinition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SphereEmissionDefinition) == 0x4);
struct Object_2 {
    u8 unknown_0[0x60];
    u32 field_60;
    u8 unknown_64[0x3C];
    Ref<Object_4> field_A0;
    Ref<Node> node_A4;
};
static_assert(sizeof(Object_2) == 0xA8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_4 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_4) == 0x74);
struct Node {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
    u8 unknown_F4[0xBC];
    u8 field_1B0;
    u8 unknown_1B1[0x3];
};
static_assert(sizeof(Node) == 0x1B4);
struct ConeEmissionDefinition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ConeEmissionDefinition) == 0x4);
struct Object_7 {
    u8 unknown_0[0x60];
    u32 field_60;
    u8 unknown_64[0x3C];
    Ref<Object_8> field_A0;
    Ref<Node> node_A4;
};
static_assert(sizeof(Object_7) == 0xA8);
struct Object_8 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_8) == 0x74);
#pragma pack(pop)
}
