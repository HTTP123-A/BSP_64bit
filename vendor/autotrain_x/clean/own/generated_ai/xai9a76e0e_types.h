// xai9a76e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a76e0e {
#pragma pack(push, 1)
struct PilotBot;
struct BotTaskDogfight;
struct Vector2f;
struct EntityPose;
struct Vector3f;
struct Unit;
struct Object_7;
struct PilotPlan;
struct Object_9;
struct Math;
struct Object_11;
struct Object_12;
struct BotStateDogfightManeuver;
struct Vector3;
struct Object_15;
struct LandMoveToState;

struct PilotBot {
    Ref<BotTaskDogfight> botTaskDogfight_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotTaskDogfight {
    u8 unknown_0[0x4];
    PilotBot field_4;
    Ref<Object_15> field_8;
    u8 unknown_C[0x8];
    Ref<Object_7> field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x8E];
    Ref<Unit> unit_B4;
    u8 unknown_B8[0x14];
    s32 field_CC;
    u8 unknown_D0[0x4];
    float field_D4;
    s32 field_D8;
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x14];
    float field_F8;
    float field_FC;
    u8 unknown_100[0x110];
    float field_210;
    u8 unknown_214[0x464];
    float field_678;
};
static_assert(sizeof(BotTaskDogfight) == 0x67C);
struct Vector2f {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    u32 field_C;
};
static_assert(sizeof(Vector2f) == 0x10);
struct EntityPose {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0xC];
    Ref<Object_9> field_14;
    Ref<Object_12> field_18;
    u8 unknown_1C[0x98];
    Ref<EntityPose> entityPose_B4;
    u8 unknown_B8[0x10];
    u8 worldValid;
    u8 unknown_C9[0x13];
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x8];
    float field_EC;
    float field_F0;
    float field_F4;
    u8 unknown_F8[0x4];
    float field_FC;
    u32 field_100;
    float field_104;
    u8 unknown_108[0x8AC];
    s32 field_9B4;
    u8 unknown_9B8[0x2AC];
    s32 field_C64;
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    Vector3f worldPosition;
    u8 unknown_108[0x8CC];
    s32 squadron;
};
static_assert(sizeof(Unit) == 0x9D8);
struct Object_7 {
    u8 unknown_0[0x20C];
    float field_20C;
    u8 unknown_210[0xC];
    float field_21C;
    u8 unknown_220[0x10];
    float field_230;
};
static_assert(sizeof(Object_7) == 0x234);
struct PilotPlan {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x20];
    s32 field_2D8;
};
static_assert(sizeof(PilotPlan) == 0x2DC);
struct Object_9 {
    u8 unknown_0[0x214];
    float field_214;
};
static_assert(sizeof(Object_9) == 0x218);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x2B];
    s32 field_2D8;
};
static_assert(sizeof(Object_12) == 0x2DC);
struct BotStateDogfightManeuver {
    s32 field_0;
    Ref<BotTaskDogfight> botTaskDogfight_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(BotStateDogfightManeuver) == 0x40);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_15 {
    u8 unknown_0[0x1EC];
    s32 field_1EC;
    float field_1F0;
};
static_assert(sizeof(Object_15) == 0x1F4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
#pragma pack(pop)
}
