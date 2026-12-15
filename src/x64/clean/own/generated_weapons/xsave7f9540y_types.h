// xsave7f9540y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave7f9540y {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct PlayerProfile;
struct Object_6;
struct Object_7;
struct Object_8;
struct RawStringTree;
struct Object_10;
struct MissionProgress;
struct CommandTarget;
struct WeaponDirector;
struct Object_14;
struct Math;
struct Object_17;
struct Object_18;
struct EntityPose;
struct Object_20;
struct Object_21;
struct ShipClass;
struct Object_23;
struct EntityCommand;
struct Object_25;
struct MissionEvents;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct PlayerProfile {
    u8 unknown_0[0x8];
    Object_2 field_8;
    s32 field_10;
    Object_3 field_14;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 unknown_30[0x10];
    Ref<Object_10> field_40;
    u8 unknown_44[0x15];
    u8 field_59;
    u8 unknown_5A[0x2];
    s32 field_5C;
    s32 field_60;
    Ref<MissionProgress> missionProgress_64;
    u8 unknown_68[0x4];
    Ref<Object_10> field_6C;
    Object_4 field_70;
    u8 unknown_7C[0xC];
    Object_4 field_88;
    u8 unknown_94[0xC];
    Object_4 field_A0;
    Object_5 field_AC;
    u8 unknown_B8[0x28];
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
};
static_assert(sizeof(PlayerProfile) == 0xF4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    s32 field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct RawStringTree {
    Ref<Object_4> field_0;
    Ref<Object_10> field_4;
    u8 unknown_8[0x4];
    Ref<Object_10> field_C;
};
static_assert(sizeof(RawStringTree) == 0x10);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x4];
    u8 field_8;
    u8 unknown_9[0x3];
    Ref<Object_10> field_C;
    Ref<Object_10> field_10;
    Ref<Object_10> field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct MissionProgress {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionProgress) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x34];
    Ref<Object_21> field_34;
    u8 unknown_38[0x10];
    s32 field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    Ref<Object_18> order;
    CommandTarget target;
    u8 unknown_5C[0x12C];
    Ref<Object_18> field_188;
    CommandTarget guard;
    u8 unknown_190[0x14];
    Ref<Object_23> field_1A4;
    u8 unknown_1A8[0xA4];
    s32 field_24C;
};
static_assert(sizeof(WeaponDirector) == 0x250);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x4];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x123];
    u8 field_184;
    u8 unknown_185[0xFF];
    s32 field_284;
    u8 unknown_288[0x2B0];
    Ref<ShipClass> shipClass_538;
    u8 unknown_53C[0x200];
    Ref<Object_20> field_73C;
    Ref<Object_25> field_740;
    u8 unknown_744[0x284];
    float field_9C8;
};
static_assert(sizeof(EntityPose) == 0x9CC);
struct Object_20 {
    u8 unknown_0[0x28];
    float field_28;
};
static_assert(sizeof(Object_20) == 0x2C);
struct Object_21 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_21) == 0x58);
struct ShipClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipClass) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct EntityCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityCommand) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct MissionEvents {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEvents) == 0x4);
#pragma pack(pop)
}
