// xai7b4170e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai7b4170e {
#pragma pack(push, 1)
struct Object_1;
struct TakeoffTask;
struct Object_3;
struct BotApproachTargetRef;
struct BotApproachRocket;
struct Rocket;
struct LandStateObserverVector;
struct Object_8;
struct Object_9;
struct LandSharedState;
struct Object_11;
struct Object_12;
struct BotStateRocketAttackRun;
struct PilotPlan;
struct RocketClass;

struct Object_1 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_1) == 0x10);
struct TakeoffTask {
    u8 unknown_0[0x310];
    Ref<Object_3> field_310;
};
static_assert(sizeof(TakeoffTask) == 0x314);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct BotApproachTargetRef {
    u8 unknown_0[0x1C];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    u8 unknown_34[0xD];
    u8 field_41;
    u8 unknown_42[0x2];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x10];
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
};
static_assert(sizeof(BotApproachTargetRef) == 0x74);
struct BotApproachRocket {
    u8 unknown_0[0x4];
    Ref<BotApproachRocket> botApproachRocket_4;
    Ref<Object_11> field_8;
    u8 unknown_C[0x8];
    Ref<Object_12> field_14;
    float field_18;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
    u8 field_20;
    u8 unknown_21[0x27];
    float field_48;
    u8 unknown_4C[0xC];
    BotApproachTargetRef field_58;
    u8 unknown_CC[0x8];
    Ref<Rocket> rocket_D4;
};
static_assert(sizeof(BotApproachRocket) == 0xD8);
struct Rocket {
    u8 unknown_0[0x314];
    Ref<RocketClass> rocketClass_314;
};
static_assert(sizeof(Rocket) == 0x318);
struct LandStateObserverVector {
    Ref<Object_8> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LandStateObserverVector) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct LandSharedState {
    s32 field_0;
    u8 unknown_4[0x8];
    LandStateObserverVector field_C;
};
static_assert(sizeof(LandSharedState) == 0x18);
struct Object_11 {
    u8 unknown_0[0x18C];
    float field_18C;
};
static_assert(sizeof(Object_11) == 0x190);
struct Object_12 {
    u8 unknown_0[0x104];
    float field_104;
    u8 unknown_108[0x1C];
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
};
static_assert(sizeof(Object_12) == 0x134);
struct BotStateRocketAttackRun {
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
static_assert(sizeof(BotStateRocketAttackRun) == 0x24);
struct PilotPlan {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x2B];
    s32 field_2D8;
};
static_assert(sizeof(PilotPlan) == 0x2DC);
struct RocketClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RocketClass) == 0x4);
#pragma pack(pop)
}
