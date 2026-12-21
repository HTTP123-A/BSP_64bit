// xai9cfa10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9cfa10e {
#pragma pack(push, 1)
struct BotStateRegistry;
struct TakeoffTask;
struct Object_3;
struct Object_4;
struct BotTaskTakeoff;
struct Object_6;
struct Object_7;
struct BotApproachTargetRef;
struct BotApproachTorpedo;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct BotTaskTorpedo;
struct BotStateTorpedoAttackRun;
struct FollowObserverMember;
struct BotStateFollow;
struct Weapon;
struct EntityPose;
struct Squadron;
struct WeaponDirector;
struct TakeoffApproach;

struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct TakeoffTask {
    u8 unknown_0[0x310];
    s32 field_310;
    u8 unknown_314[0xE8];
    Ref<Object_4> field_3FC;
    u8 unknown_400[0x4];
    Ref<Object_3> field_404;
    u8 unknown_408[0x2C];
    BotStateRegistry field_434;
};
static_assert(sizeof(TakeoffTask) == 0x438);
struct Object_3 {
    u8 unknown_0[0x3D0];
    Ref<Object_4> field_3D0;
};
static_assert(sizeof(Object_3) == 0x3D4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct BotTaskTakeoff {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskTakeoff) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_7 {
    u8 field_0;
};
static_assert(sizeof(Object_7) == 0x1);
struct BotApproachTargetRef {
    u8 unknown_0[0x41];
    u8 field_41;
    u8 unknown_42[0x6];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(BotApproachTargetRef) == 0x54);
struct BotApproachTorpedo {
    s32 field_0;
    Ref<Weapon> weapon_4;
    Ref<Object_13> field_8;
    u8 unknown_C[0x8];
    Ref<Object_10> field_14;
    u8 unknown_18[0xC];
    float field_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 field_54;
    u8 unknown_55[0x3];
    s32 field_58;
    float field_5C;
    u8 unknown_60[0x10];
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    s32 field_A4;
    u8 field_A8;
    u8 field_A9;
    u8 field_AA;
    u8 unknown_AB[0x1];
    float field_AC;
    float field_B0;
    BotApproachTargetRef field_B4;
    u8 unknown_108[0x20];
    float field_128;
    float field_12C;
    u8 field_130;
    u8 field_131;
    u8 unknown_132[0x2];
    float field_134;
};
static_assert(sizeof(BotApproachTorpedo) == 0x138);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x8];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_10) == 0x28);
struct Object_11 {
    float field_0;
    u8 unknown_4[0x4];
    Ref<BotApproachTorpedo> botApproachTorpedo_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x440];
    s32 field_440;
};
static_assert(sizeof(Object_12) == 0x444);
struct Object_13 {
    u8 unknown_0[0x18C];
    float field_18C;
    u8 unknown_190[0xD8];
    float field_268;
};
static_assert(sizeof(Object_13) == 0x26C);
struct BotTaskTorpedo {
    u8 unknown_0[0xD0];
    float field_D0;
    float field_D4;
    float field_D8;
};
static_assert(sizeof(BotTaskTorpedo) == 0xDC);
struct BotStateTorpedoAttackRun {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotStateTorpedoAttackRun) == 0x24);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(BotStateFollow) == 0x1C);
struct Weapon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Weapon) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 field_FC;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Squadron {
    u8 unknown_0[0x350];
    s32 field_350;
    u8 unknown_354[0xB0];
    u32 field_404;
};
static_assert(sizeof(Squadron) == 0x408);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct TakeoffApproach {
    u8 unknown_0[0x4];
    Ref<EntityPose> unit_4;
    u8 unknown_8[0x4];
    Ref<Squadron> squadron_C;
    u8 unknown_10[0x1C];
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(TakeoffApproach) == 0x38);
#pragma pack(pop)
}
