// xai9b3c60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b3c60e {
#pragma pack(push, 1)
struct BotStateRegistry;
struct BotStateLandBegin;
struct BotTaskLand;
struct Unit;
struct Object_5;
struct Object_6;
struct GameTuning;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct BotTask;
struct BotTaskLevelBomb;
struct BotApproachTargetRef;
struct BotApproachLevelBomb;
struct Object_16;
struct Object_17;
struct BotStateLevelBombAttackRun;
struct FollowObserverMember;
struct BotStateFollow;

struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateLandBegin {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateLandBegin) == 0x4);
struct BotTaskLand {
    s32 field_0;
    u8 unknown_4[0x308];
    u32 field_30C;
    Ref<BotStateLandBegin> botStateLandBegin_310;
    u8 unknown_314[0xE8];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Object_6> field_404;
    u8 unknown_408[0x40];
    s32 field_448;
    u8 unknown_44C[0x64];
    BotStateRegistry field_4B0;
    u8 unknown_4B4[0xE4];
    BotStateLandBegin field_598;
    u8 unknown_59C[0x1C];
    BotStateLandBegin field_5B8;
    u8 unknown_5BC[0x1C];
    BotStateLandBegin field_5D8;
    u8 unknown_5DC[0x1C];
    BotStateLandBegin field_5F8;
    u8 unknown_5FC[0x24];
    BotStateLandBegin field_620;
    u8 unknown_624[0x28];
    BotStateLandBegin field_64C;
    u8 unknown_650[0x1C];
    u8 field_66C;
    u8 field_66D;
    u8 unknown_66E[0x2];
};
static_assert(sizeof(BotTaskLand) == 0x670);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
    u8 unknown_108[0x7F8];
    s32 field_900;
};
static_assert(sizeof(Unit) == 0x904);
struct Object_5 {
    u8 unknown_0[0x458];
    s32 field_458;
    u8 unknown_45C[0xB8];
    float field_514;
};
static_assert(sizeof(Object_5) == 0x518);
struct Object_6 {
    u8 unknown_0[0x3D0];
    Ref<Unit> unit_3D0;
};
static_assert(sizeof(Object_6) == 0x3D4);
struct GameTuning {
    u8 unknown_0[0x4];
    float closeToCameraDist;
    u8 unknown_8[0x9];
    u8 field_11;
    u8 unknown_12[0x6];
    float deathModeChancesSpinning;
    u8 unknown_1C[0x11];
    u8 field_2D;
    u8 unknown_2E[0x3];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(GameTuning) == 0x34);
struct Object_8 {
    float field_0;
    u8 unknown_4[0xC];
    u8 field_10;
    u8 unknown_11[0xB];
    float field_1C;
    u8 unknown_20[0xE];
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_8) == 0x34);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_9) == 0x1C);
struct Object_10 {
    u8 field_0;
};
static_assert(sizeof(Object_10) == 0x1);
struct Object_11 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_11) == 0x54);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskLevelBomb {
    u8 unknown_0[0xDC];
    BotStateRegistry field_DC;
    u8 unknown_E0[0x10];
    u32 field_F0;
    u8 unknown_F4[0x48];
    u32 field_13C;
    u8 unknown_140[0x94];
    u32 field_1D4;
    u8 unknown_1D8[0x24];
    u32 field_1FC;
    u8 unknown_200[0x18];
    u32 field_218;
    u8 unknown_21C[0xA0];
    u32 field_2BC;
    u8 unknown_2C0[0x20];
    u32 field_2E0;
};
static_assert(sizeof(BotTaskLevelBomb) == 0x2E4);
struct BotApproachTargetRef {
    u8 unknown_0[0x41];
    u8 field_41;
    u8 unknown_42[0x6];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(BotApproachTargetRef) == 0x54);
struct BotApproachLevelBomb {
    s32 speedRatio24;
    u8 unknown_4[0x4];
    Ref<Object_17> projtime74;
    u8 unknown_C[0x8];
    Ref<Object_16> maxSpeedAc;
    u8 unknown_18[0x14];
    s32 timeErrorC4;
    BotApproachTargetRef stepC8;
    u8 unknown_84[0x20];
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    s32 field_C8;
    u8 field_CC;
    u8 field_CD;
    u8 field_CE;
    u8 unknown_CF[0x1];
    float field_D0;
    float field_D4;
    float field_D8;
};
static_assert(sizeof(BotApproachLevelBomb) == 0xDC);
struct Object_16 {
    u8 unknown_0[0xAC];
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
};
static_assert(sizeof(Object_16) == 0xBC);
struct Object_17 {
    u8 unknown_0[0x188];
    float field_188;
    u8 unknown_18C[0xDC];
    float field_268;
};
static_assert(sizeof(Object_17) == 0x26C);
struct BotStateLevelBombAttackRun {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(BotStateLevelBombAttackRun) == 0x28);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(BotStateFollow) == 0x1C);
#pragma pack(pop)
}
