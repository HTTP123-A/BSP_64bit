// xphysics6faa20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics6faa20e {
#pragma pack(push, 1)
struct ConvexHullArrays;
struct ConvexHullArrays2;
struct ConvexObject;
struct GeomMeshResourceParser;
struct ConvexObjectResourceParser;
struct Object_7;
struct InputDeviceTable;
struct Object_8;
struct Object_9;
struct D3D9Renderer;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_17;
struct Dyn;
struct Object_18;
struct Object_19;

struct ConvexHullArrays {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ConvexHullArrays) == 0x1C);
struct ConvexHullArrays2 {
    s32 field_0;
    u8 unknown_4[0x10];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(ConvexHullArrays2) == 0x1C);
struct ConvexObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ConvexObject) == 0x4);
struct GeomMeshResourceParser {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeomMeshResourceParser) == 0x4);
struct ConvexObjectResourceParser {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ConvexObjectResourceParser) == 0x8);
struct Object_7 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    u8 unknown_8[0x1C];
    u32 field_24;
};
static_assert(sizeof(Object_7) == 0x28);
struct InputDeviceTable {
    u8 unknown_0[0x70];
    Object_7 field_70;
};
static_assert(sizeof(InputDeviceTable) == 0x98);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct D3D9Renderer {
    u8 unknown_0[0x1974];
    Ref<Object_11> field_1974;
    Ref<Object_13> field_1978;
    u8 unknown_197C[0x94];
    s32 field_1A10;
    u8 unknown_1A14[0x376];
    u8 field_1D8A;
    u8 unknown_1D8B[0x1];
    u8 field_1D8C;
    u8 unknown_1D8D[0x3];
};
static_assert(sizeof(D3D9Renderer) == 0x1D90);
struct Object_11 {
    u8 unknown_0[0x28];
    Ref<Object_12> field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x28];
    Ref<Object_14> field_28;
};
static_assert(sizeof(Object_13) == 0x2C);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0xEA74];
    s32 field_EA74;
    s32 field_EA78;
    s32 field_EA7C;
    s32 field_EA80;
    s32 field_EA84;
    s32 field_EA88;
    s32 field_EA8C;
    s32 field_EA90;
    s32 field_EA94;
    s32 field_EA98;
    s32 field_EA9C;
};
static_assert(sizeof(Object_15) == 0xEAA0);
struct Object_17 {
    Ref<Object_17> field_0;
};
static_assert(sizeof(Object_17) == 0x4);
struct Dyn {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    u8 unknown_C[0x8];
    Object_17 field_14;
    u8 unknown_18[0x10];
    u32 field_28;
    u8 unknown_2C[0xC];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Dyn) == 0x44);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Dyn> dyn_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
#pragma pack(pop)
}
