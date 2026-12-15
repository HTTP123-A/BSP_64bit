// xai7b5780e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai7b5780e {
#pragma pack(push, 1)
struct PilotBot;
struct BotStateRocketGoAway;
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotStateRocketAttackRun;
struct BotApproachRocket;
struct EntityPose;
struct Object_9;
struct InterfaceRequest;
struct BotCondition;
struct CallbackOwner;
struct LandMoveToState;
struct FollowObserverMember;
struct LandFollowState;
struct Object_16;

struct PilotBot {
    Ref<BotApproachRocket> botApproachRocket_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateRocketGoAway {
    s32 field_0;
    PilotBot field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u32 field_48;
    float field_4C;
};
static_assert(sizeof(BotStateRocketGoAway) == 0x50);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    s32 widgets;
    Ref<BotApproachRocket> botApproachRocket_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(BotStateMoveTo) == 0x24);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotStateRocketAttackRun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRocketAttackRun) == 0x4);
struct BotApproachRocket {
    u32 table;
    Ref<EntityPose> entityPose_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x2C];
    s32 field_38;
    u8 unknown_3C[0x4];
    float field_40;
    u8 unknown_44[0x10];
    s32 field_54;
    u8 unknown_58[0x18];
    Ref<EntityPose> entityPose_70;
    u8 unknown_74[0x64];
    BotStateRegistry field_D8;
    u8 unknown_DC[0x10];
    u8 items_EC[33];
    u8 unknown_10D[0x1B];
    BotStateFollow field_128;
    u8 unknown_12C[0x94];
    BotStateFollow field_1C0;
    u8 unknown_1C4[0x94];
    u8 items_258[33];
    u8 unknown_279[0x3];
    u8 items_27C[33];
    u8 unknown_29D[0x4F];
    BotStateRocketAttackRun field_2EC;
};
static_assert(sizeof(BotApproachRocket) == 0x2F0);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
struct Object_9 {
    u8 unknown_0[0x1EC];
    float field_1EC;
};
static_assert(sizeof(Object_9) == 0x1F0);
struct InterfaceRequest {
    s32 field_0;
};
static_assert(sizeof(InterfaceRequest) == 0x4);
struct BotCondition {
    s32 field_0;
    InterfaceRequest field_4;
    u8 unknown_8[0x14];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(BotCondition) == 0x2C);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x18];
    CallbackOwner field_18;
};
static_assert(sizeof(LandMoveToState) == 0x1C);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandFollowState {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(LandFollowState) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_16) == 0x54);
#pragma pack(pop)
}
