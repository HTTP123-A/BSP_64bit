// xscene972f00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene972f00e {
#pragma pack(push, 1)
struct Object_3;
struct RawStringTree;
struct EntityKilledSubscription;
struct ArchiveReader;
struct Object_7;
struct EntityWarning;
struct Observer;
struct PowerupRandomNameMap;
struct WarningManager;
struct Object_11;
struct Object_12;
struct Object_13;
struct SpatialNode;
struct Object_15;
struct Object_16;
struct Object_18;
struct Object_19;
struct SpatialIndex;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_25;
struct Object_24;
struct Object_26;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct RawStringTree {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(RawStringTree) == 0xC);
struct EntityKilledSubscription {
    s32 vtable;
    String values;
    s32 entity;
    Object_3 field_10;
    s32 killReason;
    RawStringTree field_20;
};
static_assert(sizeof(EntityKilledSubscription) == 0x2C);
struct ArchiveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReader) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_7) == 0x14);
struct EntityWarning {
    s32 field_0;
    String field_4;
    s32 field_C;
    float field_10;
    s32 field_14;
    u8 unknown_18[0x54];
    u8 items_6C[17];
    u8 unknown_7D[0x3];
    Ref<Observer> observer_80;
};
static_assert(sizeof(EntityWarning) == 0x84);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct PowerupRandomNameMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupRandomNameMap) == 0x4);
struct WarningManager {
    u8 unknown_0[0xD4];
    u32 field_D4;
    u8 unknown_D8[0x30];
    PowerupRandomNameMap field_108;
};
static_assert(sizeof(WarningManager) == 0x10C);
struct Object_11 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_11) == 0x64);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_13) == 0x18);
struct SpatialNode {
    u8 unknown_0[0xFC];
    Ref<Ref<Object_16>> field_FC;
    s32 field_100;
};
static_assert(sizeof(SpatialNode) == 0x104);
struct Object_15 {
    u8 unknown_0[0x108];
    s32 field_108;
    u8 unknown_10C[0x50];
    s32 field_15C;
};
static_assert(sizeof(Object_15) == 0x160);
struct Object_16 {
    u8 unknown_0[0x15C];
    s32 field_15C;
};
static_assert(sizeof(Object_16) == 0x160);
struct Object_18 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_23> field_0;
    u32 field_4;
    u8 unknown_8[0x250];
    u32 field_258;
};
static_assert(sizeof(Object_19) == 0x25C);
struct SpatialIndex {
    u8 unknown_0[0x4];
    s32 items_4[1];
    Object_18 loose;
    u8 unknown_10[0x70];
    s32 looseCount;
    u8 cellHead[4];
};
static_assert(sizeof(SpatialIndex) == 0x88);
struct Object_20 {
    u8 unknown_0[0x3C];
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_20) == 0x44);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<Object_23> field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_24 {
    u8 items_0[12];
    Object_25 field_C;
    u8 unknown_10[0x2C];
    u32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_24) == 0x44);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_26>> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
#pragma pack(pop)
}
