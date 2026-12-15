// xscript422490e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript422490e {
#pragma pack(push, 1)
struct CountedRecord;
struct Object_2;
struct RandomWander;
struct LuaValue;
struct LuaObject;
struct Object_7;
struct LuaTable;
struct PropertyMap;
struct ScenePropertyBag;
struct DeviceClass;
struct EffectHandle;
struct Object_14;
struct GunBase;
struct PointEffect;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Node;
struct Object_23;
struct Object_24;
struct LuaObjectVector;
struct CharacterString;
struct Logic_error_std;

struct CountedRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CountedRecord) == 0x4);
struct Object_2 {
    u8 unknown_0[0x1CC];
    float field_1CC;
};
static_assert(sizeof(Object_2) == 0x1D0);
struct RandomWander {
    float start00;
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
    u8 unknown_2C[0x4];
    float field_30;
};
static_assert(sizeof(RandomWander) == 0x34);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
    u32 kind;
};
static_assert(sizeof(LuaObject) == 0x8);
struct Object_7 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_7) == 0x178);
struct LuaTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaTable) == 0x4);
struct PropertyMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PropertyMap) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct DeviceClass {
    u8 unknown_0[0x70];
    Ref<LuaObject> luaObject_70;
};
static_assert(sizeof(DeviceClass) == 0x74);
struct EffectHandle {
    Ref<LuaObject> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct GunBase {
    u8 unknown_0[0x3C];
    Ref<Object_17> field_3C;
    u8 unknown_40[0x30];
    s32 field_70;
    u8 unknown_74[0x54];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x274];
    Object_14 field_344;
    u8 unknown_350[0x4];
    Ref<Object_19> field_354;
    u8 unknown_358[0x8];
    Ref<Object_20> field_360;
};
static_assert(sizeof(GunBase) == 0x364);
struct PointEffect {
    Ref<Object_24> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x4D7];
    Ref<Object_18> field_538;
};
static_assert(sizeof(Object_17) == 0x53C);
struct Object_18 {
    u8 unknown_0[0x175];
    u8 field_175;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_18) == 0x178);
struct Object_19 {
    u8 unknown_0[0x70];
    Ref<Object_16> field_70;
};
static_assert(sizeof(Object_19) == 0x74);
struct Object_20 {
    u8 unknown_0[0x160];
    Ref<Object_21> field_160;
};
static_assert(sizeof(Object_20) == 0x164);
struct Object_21 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_23 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
    Ref<LuaObject> luaObject_4;
    Ref<LuaObject> luaObject_8;
    s32 field_C;
};
static_assert(sizeof(LuaObjectVector) == 0x10);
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
#pragma pack(pop)
}
