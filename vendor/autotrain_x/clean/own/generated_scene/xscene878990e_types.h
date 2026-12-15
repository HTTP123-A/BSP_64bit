// xscene878990e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene878990e {
#pragma pack(push, 1)
struct UnitTickElement;
struct UnitTickableEntity;
struct DamageableClass;
struct PointGroup;
struct LegacySboString;
struct Object_7;
struct LuaReader;
struct LuaObjectVector;
struct Object_8;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Landscape;
struct Object_17;
struct Object_18;
struct Node;
struct Object_20;
struct Object_21;
struct VFS;

struct UnitTickElement {
    s32 field_0;
};
static_assert(sizeof(UnitTickElement) == 0x4);
struct UnitTickableEntity {
    u32 table;
    u8 unknown_4[0xC];
    s32 nextSibling44;
    u8 unknown_14[0x10];
    s32 vptr170;
    u8 unknown_28[0x14];
    Ref<Object_18> damageStateInstance;
    u8 unknown_40[0x80];
    Ref<Object_11> field_C0;
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    UnitTickElement field_310;
    u8 unknown_314[0x34];
    s32 field_348;
    s32 field_34C;
    s32 field_350;
    Ref<Object_13> field_354;
    u8 unknown_358[0x4];
    s32 field_35C;
    u8 unknown_360[0x4];
    float field_364;
    u8 unknown_368[0xC];
    s32 field_374;
    u8 unknown_378[0x4];
    u32 field_37C;
    s32 field_380;
    s32 field_384;
    s32 field_388;
};
static_assert(sizeof(UnitTickableEntity) == 0x38C);
struct DamageableClass {
    u8 unknown_0[0x4];
    Ref<DamageableClass> refCount;
    s32 ownerRows;
    s32 field_C;
    u8 unknown_10[0x28];
    String str5cData;
    u8 unknown_40[0x4];
    u8 field_44;
    u8 unknown_45[0xB];
    s32 field_50;
};
static_assert(sizeof(DamageableClass) == 0x54);
struct PointGroup {
    u8 unknown_0[0x28];
    u32 field_28;
};
static_assert(sizeof(PointGroup) == 0x2C);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct LuaReader {
    s32 vtable;
};
static_assert(sizeof(LuaReader) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct Object_8 {
    Ref<Object_12> field_0;
    s32 field_4;
    Ref<void> field_8;
    Ref<Object_14> field_C;
    LuaReader field_10;
    LuaObjectVector field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x60];
    u32 field_60;
    Ref<Object_14> field_64;
    s32 field_68;
};
static_assert(sizeof(Object_13) == 0x6C);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
    u8 unknown_14[0x3C];
    Ref<Object_15> field_50;
};
static_assert(sizeof(Object_14) == 0x54);
struct Object_15 {
    u8 unknown_0[0x10];
    Ref<Object_20> field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Landscape {
    u8 unknown_0[0x3D0];
    Ref<Object_21> field_3D0;
};
static_assert(sizeof(Landscape) == 0x3D4);
struct Object_17 {
    Ref<u8> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
