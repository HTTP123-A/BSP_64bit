// xscene923810e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene923810e {
#pragma pack(push, 1)
struct Object_2;
struct BSP;
struct Entity;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct WeakOwnerMutex;
struct EntityRegistry;
struct PendingEntityLock;
struct SceneProperty;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct HitRecord;
struct Object_17;
struct Object_19;
struct Object_18;
struct Object_20;
struct Object_21;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct BSP {
    u8 model[1];
    u8 unknown_1[0x3];
    s32 order;
    float field_8;
    float particles;
    float capacity;
    float count;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    Ref<BSP> bsp_3C;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x60];
    s32 field_B4;
    s32 field_B8;
    u8 unknown_BC[0x8];
    s32 field_C4;
    u8 unknown_C8[0xAC];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(BSP) == 0x178);
struct Entity {
    Ref<Object_15> vtable;
    Ref<Object_15> next;
    s32 unit;
    u8 unknown_C[0x30];
    Ref<Object_4> parent;
    u8 unknown_40[0x18];
    s32 id;
    u8 inWorld;
    u8 unknown_5D[0x60];
    u8 field_BD;
    u8 unknown_BE[0x2];
};
static_assert(sizeof(Entity) == 0xC0);
struct Object_4 {
    u8 unknown_0[0x58];
    s32 field_58;
};
static_assert(sizeof(Object_4) == 0x5C);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    Ref<Object_6> field_3C;
    u32 field_40;
    u8 unknown_44[0x4];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct WeakOwnerMutex {
    s32 lifetime;
    s32 field_4;
};
static_assert(sizeof(WeakOwnerMutex) == 0x8);
struct EntityRegistry {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(EntityRegistry) == 0x8);
struct PendingEntityLock {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PendingEntityLock) == 0x8);
struct SceneProperty {
    u8 unknown_0[0x20];
    Ref<Object_13> field_20;
};
static_assert(sizeof(SceneProperty) == 0x24);
struct Object_12 {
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
static_assert(sizeof(Object_12) == 0x40);
struct Object_13 {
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
static_assert(sizeof(Object_13) == 0x40);
struct Object_14 {
    u8 unknown_0[0x40];
    Ref<Object_15> field_40;
    Ref<Object_15> field_44;
};
static_assert(sizeof(Object_14) == 0x48);
struct Object_15 {
    u8 unknown_0[0x40];
    Ref<Object_15> field_40;
    Ref<Object_15> field_44;
};
static_assert(sizeof(Object_15) == 0x48);
struct HitRecord {
    s32 unit;
    s32 body;
    float place;
    float ignoreFalloff;
    float armourSelector;
    float field_14;
    float materialKind;
    float partIndex;
    float partHits;
    float partHitCount;
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    s32 element;
    Ref<Object_18> field_3C;
    u32 field_40;
    u32 field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(HitRecord) == 0x54);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    Ref<Object_21> field_3C;
    u32 field_40;
    u8 unknown_44[0x4];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_17) == 0x54);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_18 {
    Object_19 items_0[1];
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
