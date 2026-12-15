// xscene470ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene470ba0e {
#pragma pack(push, 1)
struct AnimClass;
struct ClassEntity37;
struct AnimEntity;
struct Object_4;
struct Object_5;
struct BSP;
struct LuaStateOwner;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_12;
struct AnimClassRegistry;
struct Object_13;
struct LuaObject;
struct NamedClassBase;
struct Object_18;
struct Object_17;
struct Object_19;
struct Object_20;
struct Object_21;
struct BulletVisualClass;
struct Node;
struct Entity;
struct Object_25;
struct CloudEntity;
struct Object_27;
struct Object_28;
struct Object_29;

struct AnimClass {
    u8 unknown_0[0x4];
    s32 name;
};
static_assert(sizeof(AnimClass) == 0x8);
struct ClassEntity37 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xC0];
    Ref<AnimClass> animClass_188;
};
static_assert(sizeof(ClassEntity37) == 0x18C);
struct AnimEntity {
    u8 unknown_0[0x178];
    Ref<Object_4> field_178;
    u8 unknown_17C[0x10];
    float field_18C;
    float field_190;
};
static_assert(sizeof(AnimEntity) == 0x194);
struct Object_4 {
    u8 unknown_0[0x160];
    Ref<Object_5> field_160;
};
static_assert(sizeof(Object_4) == 0x164);
struct Object_5 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct BSP {
    u8 unknown_0[0x178];
    Ref<Object_9> field_178;
    u8 unknown_17C[0x10];
    float field_18C;
    float field_190;
};
static_assert(sizeof(BSP) == 0x194);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1A0C];
    LuaStateOwner field_1A0C;
    u8 unknown_1A10[0x7E0];
    float field_21F0;
};
static_assert(sizeof(Object_7) == 0x21F4);
struct Object_9 {
    u8 unknown_0[0x160];
    Ref<Object_10> field_160;
};
static_assert(sizeof(Object_9) == 0x164);
struct Object_10 {
    u8 unknown_0[0xC];
    Ref<Object_29> field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct AnimClassRegistry {
    s32 field_0;
    Object_12 field_4;
};
static_assert(sizeof(AnimClassRegistry) == 0x10);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_13) == 0x1C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct NamedClassBase {
    u32 table;
    String field_4;
};
static_assert(sizeof(NamedClassBase) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Object_18 field_4;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_19 {
    Ref<Object_18> field_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    u8 unknown_C[0x8];
    Ref<Object_21> field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct BulletVisualClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BulletVisualClass) == 0x4);
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
    u8 unknown_40[0x8];
    u32 views;
};
static_assert(sizeof(Node) == 0x4C);
struct Entity {
    u8 unknown_0[0x360];
    Ref<Object_25> field_360;
};
static_assert(sizeof(Entity) == 0x364);
struct Object_25 {
    u8 unknown_0[0x160];
    s32 field_160;
};
static_assert(sizeof(Object_25) == 0x164);
struct CloudEntity {
    u8 unknown_0[0x178];
    Ref<Object_27> field_178;
};
static_assert(sizeof(CloudEntity) == 0x17C);
struct Object_27 {
    u8 unknown_0[0x160];
    Ref<Object_28> field_160;
};
static_assert(sizeof(Object_27) == 0x164);
struct Object_28 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
#pragma pack(pop)
}
