// xai9a65f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a65f0e {
#pragma pack(push, 1)
struct BotApproachDepthCharge;
struct BotStateRegistry;
struct BotStateMoveTo;
struct EntityPose;
struct BotTaskDepthCharge;
struct Vector3;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct BotTask;
struct BotApproachTargetRef;
struct Object_15;
struct BotTaskDogfight;
struct CallbackOwner;
struct FollowObserverMember;
struct ObserverMember;
struct BotApproachDogfight;
struct Object_20;
struct Object_21;
struct BotStateDogfightAttackRun;
struct Observer;
struct PilotBot;

struct BotApproachDepthCharge {
    Ref<s32> speedRatio24;
    Ref<EntityPose> dropBalance2c;
    u8 unknown_8[0x4];
    Ref<Object_8> aimAltSpread34;
    u8 unknown_10[0x14];
    float bearing4c;
    u8 unknown_28[0x4];
    s32 elapsed54;
    u8 unknown_30[0x4];
    float releaseBias5c;
    u8 unknown_38[0x4];
    float fallLead64;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x40);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct EntityPose {
    u8 unknown_0[0x72C];
    Ref<Object_10> field_72C;
};
static_assert(sizeof(EntityPose) == 0x730);
struct BotTaskDepthCharge {
    s32 state;
    u8 unknown_4[0x2E0];
    Ref<EntityPose> entityPose_2E4;
    u8 unknown_2E8[0x24];
    u32 field_30C;
    Ref<EntityPose> entityPose_310;
    u8 unknown_314[0xE4];
    BotApproachDepthCharge field_3F8;
    s32 field_438;
    u8 unknown_43C[0x30];
    u8 field_46C;
    u8 unknown_46D[0x3];
    Ref<EntityPose> entityPose_470;
    u8 unknown_474[0x18];
    Ref<Object_7> field_48C;
    u8 unknown_490[0x64];
    BotStateRegistry field_4F4;
    u8 unknown_4F8[0x10];
    BotStateMoveTo field_508;
    u8 unknown_50C[0x170];
    EntityPose field_67C;
};
static_assert(sizeof(BotTaskDepthCharge) == 0xDAC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_7 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_7) == 0x60);
struct Object_8 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Object_8) == 0x36C);
struct Object_9 {
    u8 unknown_0[0x4B0];
    float field_4B0;
    u8 unknown_4B4[0x19C];
    s32 field_650;
};
static_assert(sizeof(Object_9) == 0x654);
struct Object_10 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_10) == 0x3C);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct Object_15 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct BotTaskDogfight {
    u8 unknown_0[0x20];
    Ref<PilotBot> pilotBot_20;
    u8 unknown_24[0x8];
    BotApproachTargetRef field_2C;
    u8 unknown_30[0x70];
    Object_15 field_A0;
    u8 unknown_B8[0x4C];
    BotStateRegistry field_104;
    u8 unknown_108[0x10];
    u32 field_118;
    u8 unknown_11C[0x38];
    u32 field_154;
    u8 unknown_158[0x94];
    u32 field_1EC;
    u8 unknown_1F0[0x94];
    u32 field_284;
    u8 unknown_288[0x24];
    u32 field_2AC;
    u8 unknown_2B0[0x3C];
    u32 field_2EC;
    u8 unknown_2F0[0x20];
    u32 field_310;
    u8 unknown_314[0x24];
    u32 field_338;
};
static_assert(sizeof(BotTaskDogfight) == 0x33C);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct FollowObserverMember {
    s32 field_0;
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct ObserverMember {
    s32 field_0;
};
static_assert(sizeof(ObserverMember) == 0x4);
struct BotApproachDogfight {
    s32 field_0;
    u8 unknown_4[0x28];
    CallbackOwner field_2C;
    u8 unknown_30[0x18];
    float field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x4C];
    FollowObserverMember field_A0;
    s32 field_A4;
    s32 field_A8;
    s32 field_AC;
    u8 field_B0;
    u8 unknown_B1[0x3];
    s32 field_B4;
    ObserverMember field_B8;
    u8 unknown_BC[0x14];
    u8 field_D0;
    u8 unknown_D1[0x3];
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
};
static_assert(sizeof(BotApproachDogfight) == 0xEC);
struct Object_20 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_20) == 0x54);
struct Object_21 {
    u8 unknown_0[0x3D0];
    s32 field_3D0;
};
static_assert(sizeof(Object_21) == 0x3D4);
struct BotStateDogfightAttackRun {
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
static_assert(sizeof(BotStateDogfightAttackRun) == 0x24);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct PilotBot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotBot) == 0x4);
#pragma pack(pop)
}
