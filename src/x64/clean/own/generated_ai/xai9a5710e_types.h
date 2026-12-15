// xai9a5710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a5710e {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproach;
struct BotApproachDepthCharge;
struct BotStateDepthChargeTurnTo;
struct BotTaskDepthCharge;
struct Object_7;
struct Unit;
struct Object_8;
struct Object_9;
struct GameTuning;
struct Object_10;
struct Object_12;
struct DebugDraw;
struct WeaponDirector;
struct CommandTarget;
struct ArchiveWriterRef;
struct Object_17;
struct Object_18;

struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproach {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotApproachDepthCharge {
    Ref<s32> speedRatio24;
    Ref<Unit> dropBalance2c;
    u8 unknown_8[0x4];
    Ref<Object_10> aimAltSpread34;
    u8 unknown_10[0x4];
    Ref<Object_9> aimAltBase3c;
    u8 unknown_18[0xC];
    float bearing4c;
    u8 unknown_28[0x4];
    s32 elapsed54;
    u8 unknown_30[0x4];
    float releaseBias5c;
    u8 unknown_38[0x4];
    float fallLead64;
    u8 unknown_40[0x4];
    float projError6c;
    u8 unknown_48[0x18];
    float field_60;
    u8 unknown_64[0x10];
    u8 field_74;
    u8 field_75;
    u8 field_76;
    u8 unknown_77[0x5];
    BotApproachTargetRef field_7C;
    u8 unknown_80[0x14];
    Ref<Object_8> field_94;
    u8 unknown_98[0x78];
    BotApproach field_110;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x114);
struct BotStateDepthChargeTurnTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateDepthChargeTurnTo) == 0x4);
struct BotTaskDepthCharge {
    u8 unknown_0[0x30C];
    u32 field_30C;
    Ref<BotStateDepthChargeTurnTo> botStateDepthChargeTurnTo_310;
    u8 unknown_314[0xE4];
    BotApproachDepthCharge field_3F8;
    u8 unknown_50C[0x38];
    BotStateDepthChargeTurnTo field_544;
    u8 unknown_548[0x94];
    BotStateDepthChargeTurnTo field_5DC;
    u8 unknown_5E0[0x9C];
    BotStateDepthChargeTurnTo field_67C;
    u8 unknown_680[0x20];
    BotStateDepthChargeTurnTo field_6A0;
    u8 unknown_6A4[0x20];
    BotStateDepthChargeTurnTo field_6C4;
    Ref<Object_12> field_6C8;
    u8 unknown_6CC[0x10];
    u8 field_6DC;
    u8 unknown_6DD[0x7];
    BotStateDepthChargeTurnTo field_6E4;
    u8 unknown_6E8[0x9C];
    BotStateDepthChargeTurnTo field_784;
    u8 unknown_788[0x14];
    float field_79C;
    BotStateDepthChargeTurnTo field_7A0;
};
static_assert(sizeof(BotTaskDepthCharge) == 0x7A4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Unit {
    float vtable;
    u8 unknown_4[0xC];
    u8 icon;
    u8 unknown_11[0xB];
    float paletteModelsRemaining;
    u8 unknown_20[0xE];
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
    u8 unknown_32[0x96];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
    u8 unknown_108[0x624];
    Object_7 field_72C;
};
static_assert(sizeof(Unit) == 0x730);
struct Object_8 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_8) == 0x64);
struct Object_9 {
    u8 unknown_0[0xCC];
    float field_CC;
};
static_assert(sizeof(Object_9) == 0xD0);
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
struct Object_10 {
    u8 unknown_0[0x370];
    s32 field_370;
    u8 unknown_374[0x8];
    u8 items_37C[50];
    u8 unknown_3AE[0x2];
};
static_assert(sizeof(Object_10) == 0x3B0);
struct Object_12 {
    u8 unknown_0[0x74];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(Object_12) == 0x78);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(DebugDraw) == 0xC);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x498];
    float field_498;
    u8 unknown_49C[0x8];
    float field_4A4;
    u8 unknown_4A8[0x4];
    float field_4AC;
};
static_assert(sizeof(Object_18) == 0x4B0);
#pragma pack(pop)
}
