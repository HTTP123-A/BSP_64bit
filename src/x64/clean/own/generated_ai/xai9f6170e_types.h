// xai9f6170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9f6170e {
#pragma pack(push, 1)
struct WeaponDirectorAutoTarget;
struct AutoTarget;
struct Object_3;
struct CG;
struct SquadronAutoTarget;
struct Object_6;
struct Object_7;
struct Object_8;
struct Unit;
struct BotApproach;
struct BotPathLegLock;
struct Object_12;
struct Object_13;
struct Object_14;
struct BotApproachTargetRef;
struct Object_16;
struct Object_17;

struct WeaponDirectorAutoTarget {
    s32 vtable00;
    u8 unknown_4[0x10];
    s32 search;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(WeaponDirectorAutoTarget) == 0x20);
struct AutoTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTarget) == 0x4);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct SquadronAutoTarget {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(SquadronAutoTarget) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x1D4];
    u8 field_1D4;
    u8 unknown_1D5[0x3];
};
static_assert(sizeof(Object_7) == 0x1D8);
struct Object_8 {
    u8 unknown_0[0x8];
    Ref<Unit> unit_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Unit {
    u8 unknown_0[0x3D0];
    Ref<Unit> planes;
};
static_assert(sizeof(Unit) == 0x3D4);
struct BotApproach {
    s32 field_0;
    Ref<Object_12> field_4;
    Ref<Object_14> field_8;
    s32 field_C;
    Ref<Object_13> field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(BotApproach) == 0x2C);
struct BotPathLegLock {
    s32 vtable00;
};
static_assert(sizeof(BotPathLegLock) == 0x4);
struct Object_12 {
    u8 unknown_0[0x538];
    Ref<Object_14> field_538;
    u8 unknown_53C[0x498];
    s32 field_9D4;
    u8 unknown_9D8[0x41C];
    Ref<Object_13> field_DF4;
};
static_assert(sizeof(Object_12) == 0xDF8);
struct Object_13 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_13) == 0x38);
struct Object_14 {
    u8 unknown_0[0x188];
    float field_188;
};
static_assert(sizeof(Object_14) == 0x18C);
struct BotApproachTargetRef {
    u8 unknown_0[0x14];
    Ref<Object_17> field_14;
    Ref<Object_16> field_18;
    u8 unknown_1C[0xC];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x1];
    u8 field_41;
    u8 unknown_42[0x6];
    u32 field_48;
    u8 unknown_4C[0x8];
    u32 field_54;
    u8 unknown_58[0xC];
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
};
static_assert(sizeof(BotApproachTargetRef) == 0x74);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
