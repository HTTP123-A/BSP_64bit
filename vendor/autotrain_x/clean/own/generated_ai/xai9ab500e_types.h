// xai9ab500e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9ab500e {
#pragma pack(push, 1)
struct BotTaskDogfight;
struct Object_2;
struct BotTask;
struct BotStateRegistry;
struct BotTaskDropKamikaze;
struct BotApproachTargetRef;
struct BotApproachKamikaze;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct BotApproachDropKamikaze;
struct Object_13;
struct ArchiveReaderRef;
struct Object_15;
struct Object_16;
struct Math;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct PlaneClass;
struct Object_24;

struct BotTaskDogfight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskDogfight) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotTaskDropKamikaze {
    u8 unknown_0[0xC4];
    BotStateRegistry field_C4;
    u8 unknown_C8[0x10];
    u32 field_D8;
    u8 unknown_DC[0x38];
    u32 field_114;
    u8 unknown_118[0x94];
    u32 field_1AC;
    u8 unknown_1B0[0x18];
    u32 field_1C8;
    u8 unknown_1CC[0xA0];
    u32 field_26C;
    u8 unknown_270[0xA0];
    u32 field_310;
    u8 unknown_314[0x20];
    u32 field_334;
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x338);
struct BotApproachTargetRef {
    u8 unknown_0[0x1C];
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0x19];
    u8 field_41;
    u8 unknown_42[0x6];
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    u8 field_60;
    u8 unknown_61[0x3];
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
};
static_assert(sizeof(BotApproachTargetRef) == 0x74);
struct BotApproachKamikaze {
    u32 table;
    Ref<BotApproachKamikaze> profile;
    Ref<PlaneClass> pitch20;
    Ref<Object_8> precisionMul24;
    u8 unknown_10[0x4];
    Ref<Object_16> field_14;
    float field_18;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
    float attackRange48;
    float climbAlt4c;
    u8 unknown_28[0x4];
    u32 planarDist54;
    u8 unknown_30[0x4];
    float inRange5c;
    u8 unknown_38[0x4];
    float projTimeError64;
    u8 unknown_40[0x8];
    float field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    u8 field_5C;
    u8 field_5D;
    u8 unknown_5E[0x6];
    float field_64;
    BotApproachTargetRef field_68;
    u8 unknown_DC[0x20];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xB1C];
    u8 field_C24;
    u8 unknown_C25[0x3F];
    float field_C64;
};
static_assert(sizeof(BotApproachKamikaze) == 0xC68);
struct Object_8 {
    u8 unknown_0[0x394];
    float field_394;
    float field_398;
};
static_assert(sizeof(Object_8) == 0x39C);
struct Object_9 {
    u8 unknown_0[0xC24];
    u8 field_C24;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Object_9) == 0xC28);
struct Object_10 {
    u8 unknown_0[0x458];
    s32 field_458;
    u32 field_45C;
    u8 unknown_460[0x14];
    float field_474;
    u32 field_478;
    u8 unknown_47C[0x14];
    float field_490;
};
static_assert(sizeof(Object_10) == 0x494);
struct Object_12 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_12) == 0x2);
struct BotApproachDropKamikaze {
    s32 speedRatio24;
    u8 unknown_4[0x4];
    Ref<Object_13> ref;
    u8 unknown_C[0x18];
    float field_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    BotApproachTargetRef field_30;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    s32 field_BC;
    Object_12 field_C0;
    u8 unknown_C2[0x2];
};
static_assert(sizeof(BotApproachDropKamikaze) == 0xC4);
struct Object_13 {
    u8 unknown_0[0x18C];
    float field_18C;
};
static_assert(sizeof(Object_13) == 0x190);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x80];
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
};
static_assert(sizeof(Object_16) == 0xA0);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct Object_18 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    float field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct PlaneClass {
    u8 unknown_0[0x188];
    float topSpeed;
};
static_assert(sizeof(PlaneClass) == 0x18C);
struct Object_24 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
    u8 unknown_2DC[0x8];
    u8 field_2E4;
    u8 unknown_2E5[0x3];
    float field_2E8;
};
static_assert(sizeof(Object_24) == 0x2EC);
#pragma pack(pop)
}
