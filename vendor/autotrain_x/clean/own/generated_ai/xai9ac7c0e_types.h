// xai9ac7c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9ac7c0e {
#pragma pack(push, 1)
struct BotApproachKamikaze;
struct Object_2;
struct DebugDraw;
struct Vector3f;
struct Matrix;
struct EntityPose;
struct Object_7;
struct Object_8;
struct CallbackOwner;
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskKamikaze;
struct PilotBot;
struct Math;
struct BotApproachDropKamikaze;
struct Object_18;
struct PlaneSquadron;
struct Object_20;
struct Object_21;
struct Unit;
struct BotStateFollow;
struct PlaneClass;

struct BotApproachKamikaze {
    u8 unknown_0[0x4];
    Ref<BotApproachKamikaze> profile;
    u8 unknown_8[0xC];
    Ref<Object_7> field_14;
    Ref<Object_8> field_18;
    float field_1C;
    float attackRange48;
    float climbAlt4c;
    u8 unknown_28[0x14];
    float projTimeError64;
    u8 unknown_40[0x18];
    s32 field_58;
    u8 unknown_5C[0x4];
    float field_60;
};
static_assert(sizeof(BotApproachKamikaze) == 0x64);
struct Object_2 {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(Object_2) == 0x30);
struct DebugDraw {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DebugDraw) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3f) == 0x18);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
    u8 unknown_D0[0x3C];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0xB10];
    u8 field_C24;
    u8 unknown_C25[0x43];
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct Object_7 {
    u8 unknown_0[0xA0];
    s32 field_A0;
    s32 field_A4;
    float field_A8;
};
static_assert(sizeof(Object_7) == 0xAC);
struct Object_8 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x7];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x13];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x7];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x17];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
    u8 unknown_2DC[0x8];
    u8 field_2E4;
    u8 unknown_2E5[0x3];
};
static_assert(sizeof(Object_8) == 0x2E8);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(LandSharedState) == 0x1C);
struct BotTaskKamikaze {
    u8 unknown_0[0x68];
    CallbackOwner field_68;
    u8 unknown_6C[0x70];
    BotStateRegistry field_DC;
    u8 unknown_E0[0x10];
    LandMoveToState field_F0;
    u8 unknown_F4[0x38];
    LandSharedState field_12C;
    u8 unknown_148[0x7C];
    LandSharedState field_1C4;
    u8 unknown_1E0[0x7C];
    LandSharedState field_25C;
    u8 unknown_278[0x8];
    LandSharedState field_280;
};
static_assert(sizeof(BotTaskKamikaze) == 0x29C);
struct PilotBot {
    Ref<Object_18> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct BotApproachDropKamikaze {
    u8 unknown_0[0x4];
    PilotBot roundsPending2c;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    u8 unknown_20[0x6C];
    float field_8C;
    u8 unknown_90[0x8];
    Math field_98;
    float field_9C;
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(BotApproachDropKamikaze) == 0xA4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Unit> unit_4;
    Ref<PlaneClass> planeClass_8;
    Ref<PlaneSquadron> planeSquadron_C;
    u8 unknown_10[0x8];
    Ref<Object_21> field_18;
    Ref<Object_20> field_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    u8 unknown_30[0x78];
    s32 field_A8;
    s32 field_AC;
    u8 unknown_B0[0x4];
    s32 field_B4;
    u8 unknown_B8[0x4];
    s32 field_BC;
    u8 unknown_C0[0x1];
    u8 field_C1;
    u8 unknown_C2[0x2];
};
static_assert(sizeof(Object_18) == 0xC4);
struct PlaneSquadron {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x66];
    s32 carrier;
    u8 unknown_3D4[0x10];
    s32 field_3E4;
};
static_assert(sizeof(PlaneSquadron) == 0x3E8);
struct Object_20 {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Object_20) == 0x44);
struct Object_21 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    float field_2C0;
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
    u8 unknown_2DC[0xC];
    float field_2E8;
};
static_assert(sizeof(Object_21) == 0x2EC);
struct Unit {
    u8 unknown_0[0xC64];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(Unit) == 0xC6C);
struct BotStateFollow {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(BotStateFollow) == 0x1C);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
#pragma pack(pop)
}
