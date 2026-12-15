// xai9af720e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9af720e {
#pragma pack(push, 1)
struct BotTask;
struct BotTaskKamikaze;
struct FollowObserverMember;
struct BotApproachDropKamikaze;
struct BotStateRegistry;
struct BotTaskDropKamikaze;
struct Object_7;
struct BotApproachLand;
struct LandApproach;
struct BotTaskLand;
struct Unit;
struct Object_12;
struct AirOps;
struct Object_14;
struct Object_15;
struct EntityPose;
struct AirOpsBlock;

struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskKamikaze {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskKamikaze) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotApproachDropKamikaze {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(BotApproachDropKamikaze) == 0x1C);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotTaskDropKamikaze {
    u8 unknown_0[0x310];
    s32 field_310;
    u8 unknown_314[0x1A8];
    BotStateRegistry field_4BC;
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x4C0);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_7) == 0x1C);
struct BotApproachLand {
    s32 field_0;
    Ref<EntityPose> entityPose_4;
    Ref<Object_15> field_8;
    u8 unknown_C[0xC];
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0xA];
    Ref<AirOps> airOps_2C;
    Ref<EntityPose> entityPose_30;
    s32 field_34;
    float field_38;
    float field_3C;
    float field_40;
    u8 field_44;
    u8 unknown_45[0x3];
    float field_48;
    float field_4C;
    s32 field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    u8 unknown_68[0x3C];
    float field_A4;
    u8 unknown_A8[0x4];
    float field_AC;
    float field_B0;
};
static_assert(sizeof(BotApproachLand) == 0xB4);
struct LandApproach {
    u8 unknown_0[0xB8];
    BotStateRegistry field_B8;
    u8 unknown_BC[0x10];
    u32 field_CC;
    u8 unknown_D0[0x38];
    u32 field_108;
    u8 unknown_10C[0x94];
    u32 field_1A0;
    u8 unknown_1A4[0x1C];
    u32 field_1C0;
    u8 unknown_1C4[0x1C];
    u32 field_1E0;
    u8 unknown_1E4[0x1C];
    u32 field_200;
    u8 unknown_204[0x24];
    u32 field_228;
    u8 unknown_22C[0x28];
    u32 field_254;
};
static_assert(sizeof(LandApproach) == 0x258);
struct BotTaskLand {
    u8 unknown_0[0x3FC];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0xC4];
    u32 field_4C4;
    u8 unknown_4C8[0x38];
    u32 field_500;
    u8 unknown_504[0x11C];
    u32 field_620;
};
static_assert(sizeof(BotTaskLand) == 0x624);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_12 {
    u8 unknown_0[0x9D4];
    s32 field_9D4;
};
static_assert(sizeof(Object_12) == 0x9D8);
struct AirOps {
    u8 unknown_0[0x7C];
    Ref<EntityPose> entityPose_7C;
};
static_assert(sizeof(AirOps) == 0x80);
struct Object_14 {
    u8 unknown_0[0x4E0];
    float field_4E0;
    float field_4E4;
    u8 unknown_4E8[0x44];
    s32 field_52C;
};
static_assert(sizeof(Object_14) == 0x530);
struct Object_15 {
    u8 unknown_0[0x18C];
    float field_18C;
};
static_assert(sizeof(Object_15) == 0x190);
struct EntityPose {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x24];
    Ref<AirOpsBlock> airOpsBlock_2C;
    u8 unknown_30[0x98];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct AirOpsBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsBlock) == 0x4);
#pragma pack(pop)
}
