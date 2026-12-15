// xscenead8dd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenead8dd0e {
#pragma pack(push, 1)
struct Object_2;
struct PointerArray;
struct Object_4;
struct FoliageSystem;
struct BushGroup;
struct Object_7;
struct BushGroupType;
struct Object_9;
struct Object_10;
struct Object_11;
struct TreeGroup;
struct FoliageTypeRecordVector;
struct FoliageTypeRecord;
struct Object_15;
struct Object_16;
struct FoliageRefObject;
struct Node;
struct FoliageTypeTable;
struct Object_20;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct PointerArray {
    Ref<Object_16> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Ref<BushGroup>> field_4;
    Ref<Object_9> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct FoliageSystem {
    u32 table;
    u8 foliage;
    u8 field_5;
    u8 field_6;
    u8 unknown_7[0xD];
    Object_2 field_14;
    PointerArray field_24;
    s32 field_2C;
    PointerArray field_30;
    s32 field_38;
    s32 field_3C;
    Ref<Node> node_40;
    u8 unknown_44[0x4];
    PointerArray field_48;
    s32 field_50;
    Object_4 field_54;
    u8 unknown_64[0x4];
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    u8 unknown_74[0x4];
    s32 field_78;
    String field_7C;
    String field_84;
    String field_8C;
    String field_94;
    s32 field_9C;
    s32 field_A0;
    Ref<Object_15> field_A4;
};
static_assert(sizeof(FoliageSystem) == 0xA8);
struct BushGroup {
    Ref<BushGroup> bushGroup_0;
};
static_assert(sizeof(BushGroup) == 0x4);
struct Object_7 {
    Ref<BushGroup> bushGroup_0;
    String field_4;
    String field_C;
};
static_assert(sizeof(Object_7) == 0x14);
struct BushGroupType {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BushGroupType) == 0x4);
struct Object_9 {
    Ref<BushGroup> bushGroup_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct TreeGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TreeGroup) == 0x4);
struct FoliageTypeRecordVector {
    u8 unknown_0[0x4];
    Ref<FoliageTypeRecord> foliageTypeRecord_4;
    Ref<FoliageTypeRecord> foliageTypeRecord_8;
    Ref<FoliageTypeRecord> foliageTypeRecord_C;
    Ref<FoliageTypeRecord> foliageTypeRecord_10;
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(FoliageTypeRecordVector) == 0x1C);
struct FoliageTypeRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageTypeRecord) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<FoliageRefObject> foliageRefObject_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct FoliageRefObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageRefObject) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct FoliageTypeTable {
    s32 field_0;
    FoliageTypeRecordVector field_4;
};
static_assert(sizeof(FoliageTypeTable) == 0x20);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
#pragma pack(pop)
}
