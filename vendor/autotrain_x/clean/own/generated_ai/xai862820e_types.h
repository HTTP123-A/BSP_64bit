// xai862820e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai862820e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct UnitGunneryAi;
struct Entity;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct EntityPose;
struct Object_11;
struct Vector3;
struct Object_13;
struct UnitGunneryDirectorBridge;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Gun;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x61];
    u32 field_61;
    u8 unknown_65[0x3];
};
static_assert(sizeof(Object_4) == 0x68);
struct UnitGunneryAi {
    s32 field_0;
    u8 unknown_4[0x18];
    s32 field_1C;
    u8 unknown_20[0x30];
    Ref<EntityPose> entityPose_50;
    u8 unknown_54[0x4];
    u8 field_58;
    u8 field_59;
    u8 unknown_5A[0x2];
    Ref<Object_8> field_5C;
    Ref<Object_9> field_60;
    Ref<UnitGunneryDirectorBridge> unitGunneryDirectorBridge_64;
    Ref<Object_16> field_68;
    u8 unknown_6C[0x4];
    u8 items_70[16];
    Object_2 field_80;
    u8 unknown_88[0x28];
    Object_3 field_B0;
    u32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    u8 items_CC[101];
    u8 unknown_131[0x3];
};
static_assert(sizeof(UnitGunneryAi) == 0x134);
struct Entity {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 isRemoved;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x63];
    s32 scriptKind;
};
static_assert(sizeof(Entity) == 0xC8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u32 table;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u32 table;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x2E4];
    Ref<Object_11> field_3EC;
    u8 unknown_3F0[0x40];
    float items_430[1];
};
static_assert(sizeof(EntityPose) == 0x434);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    Ref<Gun> gun_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct UnitGunneryDirectorBridge {
    Ref<UnitGunneryAi> unitGunneryAi_0;
    s32 field_4;
    s32 field_8;
    u8 field_C;
    u8 field_D;
    u8 field_E;
    u8 field_F;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(UnitGunneryDirectorBridge) == 0x14);
struct Object_15 {
    Ref<Object_3> field_0;
    Ref<Object_17> field_4;
    u8 unknown_8[0x4];
    Ref<Object_17> field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x4];
    Ref<Object_18> field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    s32 field_0;
    Ref<UnitGunneryAi> unitGunneryAi_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
#pragma pack(pop)
}
