// xnetwork419930_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork419930 {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_10;
struct Object_11;
struct GameplaySettings;
struct Game;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct AutoTarget;
struct EntityPose;
struct Vector3;
struct Object_31;
struct Object_32;
struct Bad_alloc_std;
struct Object_34;
struct Object_35;
struct Object_37;
struct Object_36;
struct Object_38;
struct Object_39;
struct Object_40;
struct UnitMessage;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;

struct SessionMessage {
    u8 unknown_0[0x20];
    u16 entries;
    u8 unknown_22[0x2];
};
static_assert(sizeof(SessionMessage) == 0x24);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_7> field_10;
    Ref<Object_7> field_14;
    Ref<Object_7> field_18;
    Ref<Object_6> field_1C;
};
static_assert(sizeof(Object_8) == 0x20);
struct Object_10 {
    Ref<Object_11> field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct GameplaySettings {
    u8 unknown_0[0x80];
    u32 field_80;
    u8 unknown_84[0x6C];
    u32 field_F0;
};
static_assert(sizeof(GameplaySettings) == 0xF4);
struct Game {
    u8 unknown_0[0x1FE4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_24) == 0x30);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    Ref<AutoTarget> autoTarget_0;
    Ref<Object_27> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct AutoTarget {
    u8 unknown_0[0x4];
    Ref<Object_27> thinkCountdown;
    Ref<Object_27> retainedScore;
    u8 unknown_C[0x4];
    float field_10;
    Ref<EntityPose> entityPose_14;
    Ref<EntityPose> entityPose_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(AutoTarget) == 0x24);
struct EntityPose {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x6A];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_31) == 0x10);
struct Object_32 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_34 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_37 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
    Object_37 field_8;
};
static_assert(sizeof(Object_36) == 0x10);
struct Object_38 {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_39>> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct UnitMessage {
    s32 table;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 unitId;
    u8 isFromGuest;
    u8 unknown_1B[0x1];
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(UnitMessage) == 0x28);
struct Object_42 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    Ref<Object_44> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
#pragma pack(pop)
}
