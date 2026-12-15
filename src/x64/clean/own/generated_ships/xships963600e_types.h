// xships963600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships963600e {
#pragma pack(push, 1)
struct PointsArray;
struct Object_3;
struct ShipIndexedPointArray;
struct PodPointerArray;
struct Object_6;
struct Object_7;
struct ShipClass;
struct ReferencePointerRange;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct VehicleClass;

struct PointsArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PointsArray) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<ReferencePointerRange> referencePointerRange_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct ShipIndexedPointArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShipIndexedPointArray) == 0xC);
struct PodPointerArray {
    s32 data;
};
static_assert(sizeof(PodPointerArray) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct ShipClass {
    s32 table;
    u8 unknown_4[0x68];
    s32 rotorParticle;
    u8 unknown_70[0xC8];
    u32 field_138;
    u8 unknown_13C[0x3E0];
    Ref<Object_19> field_51C;
    u8 unknown_520[0xC];
    s32 field_52C;
    s32 field_530;
    s32 field_534;
    u8 unknown_538[0x24];
    Ref<Object_18> field_55C;
    u8 unknown_560[0x28];
    s32 field_588;
    s32 field_58C;
    s32 field_590;
    u8 unknown_594[0x18];
    Ref<Object_17> field_5AC;
    u8 unknown_5B0[0x80];
    Ref<Object_16> field_630;
    Ref<Object_15> field_634;
    u8 unknown_638[0x18];
    PointsArray field_650;
    Ref<Object_14> field_65C;
    u8 unknown_660[0x4];
    Object_3 field_664;
    Ref<Object_13> field_674;
    ShipIndexedPointArray field_678;
    PointsArray field_684;
    PodPointerArray field_690;
    u8 unknown_694[0x10];
    Ref<Object_12> field_6A4;
    Ref<Object_11> field_6A8;
    Ref<Object_10> field_6AC;
    Ref<Object_9> field_6B0;
    u8 unknown_6B4[0xC];
    s32 field_6C0;
    s32 field_6C4;
    s32 field_6C8;
    Object_6 field_6CC;
    u32 field_6DC;
    u8 unknown_6E0[0x10];
    s32 field_6F0;
    s32 field_6F4;
    s32 field_6F8;
    u32 field_6FC;
    u8 unknown_700[0xC];
    Object_7 field_70C;
    u8 unknown_71C[0x88];
    u32 field_7A4;
    u8 unknown_7A8[0x30];
    s32 field_7D8;
    s32 field_7DC;
    s32 field_7E0;
    Object_3 field_7E4;
    Object_3 field_7F4;
};
static_assert(sizeof(ShipClass) == 0x804);
struct ReferencePointerRange {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReferencePointerRange) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
    u8 unknown_70[0x799];
    u8 field_809;
    u8 unknown_80A[0x2];
};
static_assert(sizeof(VehicleClass) == 0x80C);
#pragma pack(pop)
}
