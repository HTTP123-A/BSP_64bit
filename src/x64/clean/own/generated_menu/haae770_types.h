#pragma once
#include "../auto/auto_support.h"

namespace game::haae770 {
#pragma pack(push, 1)
struct GuiMovie;
struct Object_3;
struct GeneratedModel;
struct MeshObject;
struct Geometry;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct DrawSection;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;

struct GuiMovie {
    u8 unknown_0[0x20];
    u32 size;
    u8 unknown_24[0x28];
    Ref<GeneratedModel> sceneNode;
    u32 colour;
    u8 unknown_54[0x20];
    u8 field_74;
    u8 unknown_75[0x7B];
    Ref<Object_3> source;
    u8 firstPair;
    u8 unknown_F5[0x7];
    s32 button;
};
static_assert(sizeof(GuiMovie) == 0x100);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    u32 field_4;
    Ref<Object_13> field_8;
    s32 field_C;
    u8 unknown_10[0x24];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_8) == 0x48);
struct Object_9 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u16 field_6;
    u16 field_8;
    u16 field_A;
};
static_assert(sizeof(Object_10) == 0xC);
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
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_13 {
    u8 items_0[1];
};
static_assert(sizeof(Object_13) == 0x1);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
