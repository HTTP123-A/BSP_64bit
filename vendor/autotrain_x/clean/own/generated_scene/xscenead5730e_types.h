// xscenead5730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscenead5730e {
#pragma pack(push, 1)
struct PointerArray;
struct Object_3;
struct Object_4;
struct FoliageSystem;
struct Foliage;
struct FoliageOwner;
struct Object_7;
struct Object_9;
struct Object_8;
struct TreeGroupType;
struct Object_11;
struct Object_12;
struct FoliageTypeRecord;
struct FoliageRefObject;
struct Object_16;
struct Object_17;
struct Object_18;
struct CharacterString;
struct Logic_error_std;
struct TreeGroupInstance;
struct Object_22;
struct TerrainRenderObject;

struct PointerArray {
    Ref<Ref<Object_8>> block;
    s32 count;
};
static_assert(sizeof(PointerArray) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct FoliageSystem {
    u8 unknown_0[0x11];
    u8 field_11;
    u8 unknown_12[0x2A];
    s32 field_3C;
    u8 unknown_40[0x8];
    PointerArray field_48;
    s32 field_50;
    Object_3 field_54;
    u8 unknown_60[0x4];
    Object_4 field_64;
};
static_assert(sizeof(FoliageSystem) == 0x74);
struct Foliage {
    u8 unknown_0[0x11];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Foliage) == 0x14);
struct FoliageOwner {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(FoliageOwner) == 0x14);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_8 {
    u8 unknown_0[0x38];
    Object_9 field_38;
};
static_assert(sizeof(Object_8) == 0x40);
struct TreeGroupType {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TreeGroupType) == 0x4);
struct Object_11 {
    Ref<TerrainRenderObject> terrainRenderObject_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    Ref<TreeGroupInstance> treeGroupInstance_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct FoliageTypeRecord {
    u8 unknown_0[0xC];
    String field_C;
    String field_14;
    String field_1C;
};
static_assert(sizeof(FoliageTypeRecord) == 0x24);
struct FoliageRefObject {
    Ref<Object_17> field_0;
    Ref<Object_16> field_4;
    u8 unknown_8[0x20];
    String field_28;
    String field_30;
    String field_38;
    Ref<Object_18> field_40;
};
static_assert(sizeof(FoliageRefObject) == 0x44);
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
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct TreeGroupInstance {
    s32 field_0;
    Ref<TreeGroupInstance> treeGroupInstance_4;
};
static_assert(sizeof(TreeGroupInstance) == 0x8);
struct Object_22 {
    Ref<TreeGroupInstance> treeGroupInstance_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct TerrainRenderObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TerrainRenderObject) == 0x4);
#pragma pack(pop)
}
