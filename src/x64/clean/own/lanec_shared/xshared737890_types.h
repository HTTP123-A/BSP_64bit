// xshared737890_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared737890 {
#pragma pack(push, 1)
struct Object_1;
struct DrawSection;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct List;
struct RefCountedCFF21C;
struct Object_11;
struct DecalList;
struct Object_12;
struct Object_13;
struct Material;
struct SessionMessage;
struct StationaryProp;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct LandVehicle;
struct Object_26;

struct Object_1 {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x8];
    Ref<Object_4> field_18;
    Ref<DrawSection> drawSection_1C;
};
static_assert(sizeof(Object_1) == 0x20);
struct DrawSection {
    u8 unknown_0[0x8];
    s32 primitiveType;
    u8 unknown_C[0x30];
    Ref<Object_6> firstStream;
    u8 unknown_40[0xC];
    s32 vertexStreamCount;
};
static_assert(sizeof(DrawSection) == 0x50);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x14];
    Ref<Object_5> field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0xCC];
    s32 field_CC;
};
static_assert(sizeof(Object_7) == 0xD0);
struct List {
    u8 unknown_0[0x4];
    s32 end;
    s32 count;
};
static_assert(sizeof(List) == 0xC);
struct RefCountedCFF21C {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_12> field_10;
    s32 field_14;
    Ref<Object_13> field_18;
    Ref<DrawSection> drawSection_1C;
    s32 field_20;
    List field_24;
};
static_assert(sizeof(RefCountedCFF21C) == 0x30);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct DecalList {
    u8 unknown_0[0x8];
    Object_11 field_8;
};
static_assert(sizeof(DecalList) == 0x14);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_13) == 0x20);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x10C];
    u32 field_110;
};
static_assert(sizeof(SessionMessage) == 0x114);
struct StationaryProp {
    u8 unknown_0[0x19C];
    s32 field_19C;
};
static_assert(sizeof(StationaryProp) == 0x1A0);
struct Object_17 {
    s32 field_0;
    u8 unknown_4[0x48];
    u32 field_4C;
};
static_assert(sizeof(Object_17) == 0x50);
struct Object_18 {
    s32 field_0;
    u8 unknown_4[0x48];
    u32 field_4C;
};
static_assert(sizeof(Object_18) == 0x50);
struct Object_19 {
    u8 unknown_0[0x4C];
    u32 field_4C;
};
static_assert(sizeof(Object_19) == 0x50);
struct Object_20 {
    float field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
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
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_23) == 0x40);
struct Object_24 {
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
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_24) == 0x40);
struct LandVehicle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandVehicle) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
