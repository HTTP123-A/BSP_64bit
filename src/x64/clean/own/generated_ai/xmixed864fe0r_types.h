// xmixed864fe0r_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmixed864fe0r {
#pragma pack(push, 1)
struct Object_2;
struct UnitGunneryAi;
struct Vector3;
struct Object_3;
struct Object_6;
struct EntityPose;
struct Object_7;
struct UnitGunneryDirectorBridge;
struct Entity;
struct GunneryTargetRecord;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Gun;
struct Object_17;
struct Object_18;
struct CommandTarget;
struct WeaponDirector;
struct Object_21;
struct Object_22;
struct Object_23;
struct UnitGunneryVisibility;
struct Recon;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Entity> entity_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct UnitGunneryAi {
    u8 unknown_0[0x50];
    Ref<EntityPose> entityPose_50;
    u8 unknown_54[0x4];
    u8 field_58;
    u8 field_59;
    u8 unknown_5A[0x2];
    Ref<Object_22> field_5C;
    Ref<Object_23> field_60;
    Ref<UnitGunneryDirectorBridge> unitGunneryDirectorBridge_64;
    Ref<UnitGunneryVisibility> unitGunneryVisibility_68;
    float field_6C;
    u8 items_70[64];
    Object_2 field_B0;
    u8 unknown_B8[0x4];
    u32 field_BC;
};
static_assert(sizeof(UnitGunneryAi) == 0xC0);
struct Vector3 {
    float field_0;
};
static_assert(sizeof(Vector3) == 0x4);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Entity> entity_4;
    float field_8;
    Ref<Object_2> field_C;
    Ref<Entity> entity_10;
    Ref<Entity> entity_14;
    u8 unknown_18[0x4];
    Ref<Object_6> field_1C;
    u8 unknown_20[0x4];
    Ref<Ref<Entity>> field_24;
    u32 field_28;
    Ref<Entity> entity_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    u32 field_4C;
    Ref<Ref<Entity>> field_50;
    Vector3 field_54;
    float field_58;
    float field_5C;
    Vector3 field_60;
    float field_64;
    s32 items_68[1];
    s32 items_6C[80];
    u32 field_1AC;
};
static_assert(sizeof(Object_3) == 0x1B0);
struct Object_6 {
    u8 unknown_0[0x398];
    Ref<Object_15> field_398;
};
static_assert(sizeof(Object_6) == 0x39C);
struct EntityPose {
    u8 items_0[4];
    u8 unknown_4[0x50];
    Ref<Recon> recon_54;
    u8 unknown_58[0x5];
    u8 field_5D;
    u8 unknown_5E[0x3];
    u8 field_61;
    u8 unknown_62[0x66];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x28C];
    s32 items_394[1];
};
static_assert(sizeof(EntityPose) == 0x398);
struct Object_7 {
    u8 unknown_0[0x88];
    float field_88;
};
static_assert(sizeof(Object_7) == 0x8C);
struct UnitGunneryDirectorBridge {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryDirectorBridge) == 0x4);
struct Entity {
    u32 table;
    u32 next;
    u8 unknown_8[0x8];
    Ref<GunneryTargetRecord> gunneryTargetRecord_10;
    u8 unknown_14[0xB0];
    s32 scriptKind;
    u8 worldIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
};
static_assert(sizeof(Entity) == 0x108);
struct GunneryTargetRecord {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(GunneryTargetRecord) == 0x20);
struct Object_11 {
    u8 unknown_0[0xDE8];
    Ref<Object_12> field_DE8;
};
static_assert(sizeof(Object_11) == 0xDEC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Entity> entity_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Entity> entity_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    Ref<Gun> gun_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Gun {
    u8 unknown_0[0x3F4];
    Ref<Object_17> gunClass;
};
static_assert(sizeof(Gun) == 0x3F8);
struct Object_17 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_17) == 0x84);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct UnitGunneryVisibility {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryVisibility) == 0x4);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
#pragma pack(pop)
}
