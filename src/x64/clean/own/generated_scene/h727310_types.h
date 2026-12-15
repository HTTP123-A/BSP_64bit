#pragma once
#include "../auto/auto_support.h"

namespace game::h727310 {
#pragma pack(push, 1)
struct GeomMeshElementVector;
struct MSVC;
struct Object_4;
struct GeomMeshResourceParser;
struct StructuredNode;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_8;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;

struct GeomMeshElementVector {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(GeomMeshElementVector) == 0xC);
struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct GeomMeshResourceParser {
    u8 unknown_0[0x8];
    GeomMeshElementVector field_8;
    u8 unknown_14[0x4];
    MSVC field_18;
    u8 unknown_1C[0xC];
    Object_4 field_28;
};
static_assert(sizeof(GeomMeshResourceParser) == 0x34);
struct StructuredNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredNode) == 0x4);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    Object_6 field_4;
    Object_6 field_C;
    u8 unknown_14[0x8];
    Ref<Object_11> field_1C;
    float field_20;
    float field_24;
    float field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    Ref<GeomMeshResourceParser> geomMeshResourceParser_38;
    u8 unknown_3C[0x4];
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_7) == 0x58);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_12> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_8 {
    u8 items_0[1];
    u8 unknown_1[0xF];
    u8 items_10[1];
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_11 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u32 field_2C;
};
static_assert(sizeof(Object_11) == 0x30);
struct Object_12 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_13> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
#pragma pack(pop)
}
