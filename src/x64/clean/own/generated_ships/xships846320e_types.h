// xships846320e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships846320e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Shipyard;
struct Object_4;
struct Object_5;
struct Object_6;
struct EntityPose;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Entity;
struct LuaObject;
struct Object_14;
struct Object_16;
struct Object_17;
struct SizedStoragePool;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Shipyard {
    u8 unknown_0[0x470];
    Object_2 field_470;
    u8 unknown_47C[0x4];
    Object_3 field_480;
    u8 unknown_48C[0x2E4];
    char field_770;
    u8 unknown_771[0xB];
};
static_assert(sizeof(Shipyard) == 0x77C);
struct Object_4 {
    u8 field_0;
    u8 unknown_1[0x1];
    u16 field_2;
    Ref<Object_11> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
    Ref<EntityPose> entityPose_C;
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_6) == 0x64);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x24];
    Ref<Object_9> field_2C;
    Ref<Entity> entity_30;
    u8 unknown_34[0x14];
    Ref<Object_11> field_48;
    u32 field_4C;
};
static_assert(sizeof(Object_8) == 0x50);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_10) == 0x1FE8);
struct Object_11 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_11) == 0x178);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
    u8 unknown_C[0x14];
    u32 field_20;
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_17) == 0x74);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
