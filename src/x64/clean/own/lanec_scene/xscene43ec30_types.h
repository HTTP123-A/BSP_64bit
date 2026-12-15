// xscene43ec30_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene43ec30 {
#pragma pack(push, 1)
struct ResourceNameTree;
struct Object_2;
struct Object_3;
struct Object_4;
struct EnumTable;
struct Object_7;
struct CString;
struct SurfacePointerArray;
struct Object_10;
struct VertexDeclaration;
struct LuaObject;
struct GunBot;
struct MaterialPassPairs;
struct Object_15;
struct PointerArray;
struct Object_17;
struct TRIV;
struct StructuredNode;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Waterdrops;
struct Object_29;
struct Object_28;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct StreamReader;

struct ResourceNameTree {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ResourceNameTree) == 0x8);
struct Object_2 {
    Ref<ResourceNameTree> resourceNameTree_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<ResourceNameTree> resourceNameTree_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct EnumTable {
    u8 unknown_0[0x8];
    Ref<Object_7> items_8[1];
};
static_assert(sizeof(EnumTable) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_7> field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct CString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CString) == 0x4);
struct SurfacePointerArray {
    Ref<Object_10> field_0;
    s32 field_4;
};
static_assert(sizeof(SurfacePointerArray) == 0x8);
struct Object_10 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct VertexDeclaration {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(VertexDeclaration) == 0x14);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct GunBot {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    u16 field_38;
    u16 field_3A;
    s32 field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    s32 field_50;
    float field_54;
};
static_assert(sizeof(GunBot) == 0x58);
struct MaterialPassPairs {
    Ref<Object_15> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialPassPairs) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct PointerArray {
    Ref<Object_17> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct Object_17 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct TRIV {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(TRIV) == 0x2C);
struct StructuredNode {
    Ref<Object_20> streams;
};
static_assert(sizeof(StructuredNode) == 0x4);
struct Object_20 {
    u8 unknown_0[0x8];
    Ref<StreamReader> streamReader_8;
    u8 unknown_C[0x14];
    u32 field_20;
};
static_assert(sizeof(Object_20) == 0x24);
struct Object_21 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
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
    s32 field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_26) == 0x1C);
struct Waterdrops {
    u8 unknown_0[0x190];
    s32 field_190;
};
static_assert(sizeof(Waterdrops) == 0x194);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_28 {
    u8 unknown_0[0xFC];
    Object_29 field_FC;
};
static_assert(sizeof(Object_28) == 0x104);
struct Object_30 {
    Ref<Object_30> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    Ref<Object_33> field_0;
    Ref<Object_33> field_4;
    Ref<Object_33> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_33) == 0x18);
struct Object_34 {
    Ref<Object_31> field_0;
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_36 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct StreamReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamReader) == 0x4);
#pragma pack(pop)
}
