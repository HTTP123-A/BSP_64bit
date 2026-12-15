// xeffectsaf3440y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsaf3440y {
#pragma pack(push, 1)
struct EffectTraceLine;
struct Object_2;
struct Object_4;
struct MeshObject;
struct Geometry;
struct Object_7;
struct Material;
struct DrawSection;
struct SizedStoragePool;
struct Object_11;
struct Node;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;

struct EffectTraceLine {
    u8 unknown_0[0x184];
    Ref<Object_2> field_184;
    s32 field_188;
    s32 field_18C;
    s32 field_190;
    u8 unknown_194[0xC];
    float field_1A0;
    u8 unknown_1A4[0x8];
    u32 field_1AC;
};
static_assert(sizeof(EffectTraceLine) == 0x1B0);
struct Object_2 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    s32 field_8;
    u8 unknown_C[0x14];
    s32 field_20;
    u8 unknown_24[0x1C];
    s32 field_40;
    s32 field_44;
    s32 field_48;
    Ref<Ref<Object_11>> field_4C;
};
static_assert(sizeof(Object_2) == 0x50);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Material {
    u8 unknown_0[0x4];
    s32 references;
};
static_assert(sizeof(Material) == 0x8);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_11 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Node {
    u8 unknown_0[0x70];
    u8 field_70;
    u8 unknown_71[0x9];
    u8 field_7A;
    u8 unknown_7B[0x111];
    Ref<Node> node_18C;
    u8 unknown_190[0x24];
    Ref<MeshObject> meshObject_1B4;
    u8 unknown_1B8[0x20];
    float field_1D8;
};
static_assert(sizeof(Node) == 0x1DC);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x198];
    Ref<Object_15> field_198;
};
static_assert(sizeof(Object_14) == 0x19C);
struct Object_15 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
