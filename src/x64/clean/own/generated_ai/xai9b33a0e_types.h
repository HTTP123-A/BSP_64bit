// xai9b33a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b33a0e {
#pragma pack(push, 1)
struct TimeFreqPair;
struct BotApproach;
struct BotApproachLand;
struct Object_4;
struct Object_5;
struct CommandTarget;
struct AirOps;
struct Object_8;
struct BotStateFollow;
struct BotTaskLand;
struct DebugDraw;
struct ArchiveWriterRef;
struct Object_13;
struct Object_14;
struct WeaponDirector;
struct EntityPose;
struct BotTask;
struct BotStateLandBegin;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct TimeFreqPair {
    float field_0;
};
static_assert(sizeof(TimeFreqPair) == 0x4);
struct BotApproach {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotApproachLand {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Object_4> field_C;
    u8 unknown_10[0x8];
    Ref<BotTask> botTask_18;
    u8 unknown_1C[0x10];
    Ref<AirOps> airOps_2C;
    Ref<Object_5> field_30;
    Ref<AirOps> airOps_34;
    float field_38;
    float field_3C;
    float field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    u8 unknown_4C[0x8];
    s32 field_54;
    s32 field_58;
    u8 unknown_5C[0x4];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    u8 unknown_74[0x38];
    TimeFreqPair field_AC;
    float field_B0;
    u8 unknown_B4[0x18];
    BotApproach field_CC;
};
static_assert(sizeof(BotApproachLand) == 0xD0);
struct Object_4 {
    u8 unknown_0[0x3D0];
    Ref<Object_5> field_3D0;
};
static_assert(sizeof(Object_4) == 0x3D4);
struct Object_5 {
    u8 unknown_0[0x72C];
    Ref<Object_14> field_72C;
};
static_assert(sizeof(Object_5) == 0x730);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct AirOps {
    u8 unknown_0[0x7C];
    Ref<Object_8> field_7C;
};
static_assert(sizeof(AirOps) == 0x80);
struct Object_8 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_8) == 0x60);
struct BotStateFollow {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(BotStateFollow) == 0x1C);
struct BotTaskLand {
    u8 unknown_0[0x30C];
    u32 field_30C;
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE4];
    BotApproachLand field_3F8;
    u8 unknown_4C8[0x38];
    u8 items_500[25];
    u8 unknown_519[0x7F];
    u8 items_598[25];
    u8 unknown_5B1[0x7];
    u8 items_5B8[25];
    u8 unknown_5D1[0x7];
    u8 items_5D8[25];
    u8 unknown_5F1[0x7];
    u8 items_5F8[25];
    u8 unknown_611[0xF];
    u8 items_620[25];
    u8 unknown_639[0x13];
    u32 field_64C;
};
static_assert(sizeof(BotTaskLand) == 0x650);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(DebugDraw) == 0xC);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x7FC];
    u8 field_904;
    u8 unknown_905[0x3];
};
static_assert(sizeof(EntityPose) == 0x908);
struct BotTask {
    u8 unknown_0[0x268];
    u8 field_268;
    u8 unknown_269[0x3];
};
static_assert(sizeof(BotTask) == 0x26C);
struct BotStateLandBegin {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(BotStateLandBegin) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4F0];
    float field_4F0;
};
static_assert(sizeof(Object_19) == 0x4F4);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    u8 unknown_8[0x1C];
    float field_24;
    u8 unknown_28[0x80];
    float field_A8;
};
static_assert(sizeof(Object_20) == 0xAC);
struct Object_21 {
    u8 unknown_0[0x72C];
    Ref<Object_22> field_72C;
};
static_assert(sizeof(Object_21) == 0x730);
struct Object_22 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_22) == 0x3C);
#pragma pack(pop)
}
