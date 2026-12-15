// xeffects476440e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects476440e {
#pragma pack(push, 1)
struct Object_2;
struct CloudClassRegistry;
struct CloudParticleArray;
struct Object_4;
struct Object_5;
struct CloudEntity;
struct Object_8;
struct Object_7;
struct Object_9;
struct CloudInstance;
struct CloudManager;
struct LuaStateOwner;
struct Object_12;
struct UnitPartInstance;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Node;
struct Object_21;
struct CloudClass;
struct Object_24;
struct Object_25;
struct Object_26;
struct LuaObject;
struct NamedClassBase;
struct Object_30;
struct Object_29;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Atmosphere;
struct Object_36;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct CloudClassRegistry {
    s32 field_0;
    Object_2 field_4;
};
static_assert(sizeof(CloudClassRegistry) == 0x10);
struct CloudParticleArray {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(CloudParticleArray) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct CloudEntity {
    u8 unknown_0[0x3C];
    Ref<Object_16> field_3C;
    u8 unknown_40[0x34];
    u32 field_74;
    u8 unknown_78[0xF8];
    Ref<Object_15> field_170;
    Ref<Object_21> field_174;
    Ref<Object_9> field_178;
    u8 unknown_17C[0xC];
    Ref<Object_7> field_188;
    u8 unknown_18C[0x18];
    Ref<CloudInstance> cloudInstance_1A4;
};
static_assert(sizeof(CloudEntity) == 0x1A8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Object_8 field_4;
    u8 unknown_C[0x1C];
    s32 field_28;
    u8 unknown_2C[0x8];
    Ref<Object_9> field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct Object_9 {
    u8 unknown_0[0x160];
    Ref<Object_19> field_160;
};
static_assert(sizeof(Object_9) == 0x164);
struct CloudInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudInstance) == 0x4);
struct CloudManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudManager) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_12 {
    u8 unknown_0[0x19E8];
    Ref<Atmosphere> atmosphere_19E8;
    s32 field_19EC;
    u8 unknown_19F0[0x1C];
    LuaStateOwner field_1A0C;
};
static_assert(sizeof(Object_12) == 0x1A10);
struct UnitPartInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct Object_15 {
    u8 unknown_0[0x10];
    Ref<Object_36> field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_16 {
    u8 unknown_0[0x3C];
    Ref<Object_16> field_3C;
    u8 unknown_40[0x320];
    Ref<Object_17> field_360;
};
static_assert(sizeof(Object_16) == 0x364);
struct Object_17 {
    u8 unknown_0[0x160];
    Ref<Object_18> field_160;
};
static_assert(sizeof(Object_17) == 0x164);
struct Object_18 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
    u8 unknown_40[0x8];
    u32 views;
};
static_assert(sizeof(Node) == 0x4C);
struct Object_21 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_21) == 0x20);
struct CloudClass {
    s32 center;
    u8 unknown_4[0x28];
    String texture;
};
static_assert(sizeof(CloudClass) == 0x34);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    Ref<Object_26> field_0;
    Ref<Object_26> field_4;
    Ref<Object_26> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_26) == 0x1C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct NamedClassBase {
    u32 table;
    String field_4;
    u8 unknown_C[0x1C];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(NamedClassBase) == 0x34);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_29 {
    u8 unknown_0[0x4];
    Object_30 field_4;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_31 {
    Ref<Object_30> field_0;
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_32> field_0;
    Ref<Object_32> field_4;
    Ref<Object_32> field_8;
    u8 unknown_C[0x8];
    Ref<Object_33> field_14;
};
static_assert(sizeof(Object_32) == 0x18);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
#pragma pack(pop)
}
