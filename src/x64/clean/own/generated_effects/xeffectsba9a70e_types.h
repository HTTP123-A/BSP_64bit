// xeffectsba9a70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsba9a70e {
#pragma pack(push, 1)
struct RegisteredType4Tracer;
struct Object_2;
struct Object_3;
struct Object_4;
struct Node;
struct Object_6;
struct TracerParameterCurve;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Material;
struct Object_13;
struct TaggedLeaf;
struct Object_16;
struct MeshObject;
struct Geometry;
struct Object_19;
struct DrawSection;
struct CloudManager;
struct Object_22;
struct Effect;

struct RegisteredType4Tracer {
    u8 unknown_0[0x210];
    float field_210;
};
static_assert(sizeof(RegisteredType4Tracer) == 0x214);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_4) == 0x30);
struct Node {
    s32 vtable;
    u8 unknown_4[0x188];
    float field_18C;
    Ref<Object_13> field_190;
    Object_2 field_194;
    s32 field_1A0;
    s32 field_1A4;
    s32 field_1A8;
    s32 field_1AC;
    u8 unknown_1B0[0x4];
    float field_1B4;
    s32 field_1B8;
    Ref<Material> material_1BC;
    u8 field_1C0;
    u8 unknown_1C1[0x17];
    float field_1D8;
    float field_1DC;
    float field_1E0;
    float field_1E4;
    float field_1E8;
    float field_1EC;
    float field_1F0;
    float field_1F4;
    s32 field_1F8;
    float field_1FC;
    u8 field_200;
    u8 field_201;
    u8 field_202;
    u8 unknown_203[0x1];
    float field_204;
    u8 unknown_208[0xC];
    float field_214;
    u8 unknown_218[0xC];
    float field_224;
    float field_228;
    float field_22C;
    u8 unknown_230[0x14];
    Ref<TaggedLeaf> taggedLeaf_244;
    Ref<Object_11> field_248;
    u8 field_24C;
    u8 unknown_24D[0x3];
    s32 field_250;
    Ref<Node> node_254;
    u32 field_258;
    u8 unknown_25C[0xC];
    u32 field_268;
    u8 unknown_26C[0xC];
    u32 field_278;
    u8 unknown_27C[0xC];
    u32 field_288;
    u8 unknown_28C[0x27C];
    u32 field_508;
    u8 unknown_50C[0x27C];
    s32 field_788;
    s32 field_78C;
    s32 field_790;
    s32 field_794;
};
static_assert(sizeof(Node) == 0x798);
struct Object_6 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_6) == 0x30);
struct TracerParameterCurve {
    s32 vtable;
    s32 value;
    Ref<Object_8> slope;
    s32 field_C;
    s32 field_10;
    s32 count;
    s32 current;
};
static_assert(sizeof(TracerParameterCurve) == 0x1C);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Material {
    u8 unknown_0[0x7C];
    Ref<Effect> shader;
};
static_assert(sizeof(Material) == 0x80);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    float field_8;
    Ref<Geometry> geometry_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x18];
    s32 field_30;
    s32 field_34;
    u32 field_38;
};
static_assert(sizeof(Object_13) == 0x3C);
struct TaggedLeaf {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TaggedLeaf) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x58];
    s32 field_60;
};
static_assert(sizeof(Geometry) == 0x64);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct CloudManager {
    u8 unknown_0[0x60];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(CloudManager) == 0x70);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
#pragma pack(pop)
}
