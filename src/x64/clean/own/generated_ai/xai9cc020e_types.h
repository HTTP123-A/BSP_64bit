// xai9cc020e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9cc020e {
#pragma pack(push, 1)
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotStateStrafeAttackRun;
struct BotTaskStrafe;
struct BotTask;
struct Unit;
struct Object_8;
struct WeaponDirector;
struct CommandTarget;
struct Object_11;
struct BotApproachTakeoff;
struct EntityPose;
struct Plane;
struct TakeoffTask;
struct Math;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct PlaneClass;
struct Vector2f;
struct Vector3;
struct Object_28;
struct GameTuning;
struct Object_30;

struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    s32 widgets;
    Ref<BotTaskStrafe> botTaskStrafe_4;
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
struct BotStateStrafeAttackRun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateStrafeAttackRun) == 0x4);
struct BotTaskStrafe {
    s32 field_0;
    u8 unknown_4[0x34];
    s32 field_38;
    u8 unknown_3C[0x4];
    float field_40;
    u8 unknown_44[0x90];
    BotStateRegistry field_D4;
    u8 unknown_D8[0x10];
    u8 items_E8[33];
    u8 unknown_109[0x1B];
    BotStateFollow field_124;
    u8 unknown_128[0x94];
    BotStateFollow field_1BC;
    u8 unknown_1C0[0x94];
    u8 items_254[33];
    u8 unknown_275[0x3];
    u8 items_278[33];
    u8 unknown_299[0x47];
    BotStateStrafeAttackRun field_2E0;
    u8 unknown_2E4[0x2C];
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE8];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Object_8> field_404;
    u8 unknown_408[0x40];
    u8 field_448;
    u8 unknown_449[0x3];
    s32 field_44C;
    u8 unknown_450[0x18];
    s32 field_468;
    u8 unknown_46C[0x60];
    BotStateRegistry field_4CC;
    u8 unknown_4D0[0x10];
    BotStateFollow field_4E0;
    u8 unknown_4E4[0x38];
    BotStateFollow field_51C;
    u8 unknown_520[0x94];
    BotStateFollow field_5B4;
    u8 unknown_5B8[0x94];
    BotStateFollow field_64C;
    u8 unknown_650[0x88];
    BotStateFollow field_6D8;
};
static_assert(sizeof(BotTaskStrafe) == 0x6DC);
struct BotTask {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(BotTask) == 0x54);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_8 {
    u8 unknown_0[0x370];
    s32 field_370;
};
static_assert(sizeof(Object_8) == 0x374);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct BotApproachTakeoff {
    s32 field_0;
    u8 unknown_4[0x28];
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(BotApproachTakeoff) == 0x38);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0xAF0];
    s32 field_BF4;
};
static_assert(sizeof(EntityPose) == 0xBF8);
struct Plane {
    u8 unknown_0[0x94];
    float field_94;
    u8 unknown_98[0x4];
    float field_9C;
    u8 unknown_A0[0x4];
    float field_A4;
    u8 unknown_A8[0x4];
    float field_AC;
    u8 unknown_B0[0x18];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
    u8 unknown_108[0x430];
    Ref<PlaneClass> planeClass_538;
    u8 unknown_53C[0x1F0];
    Ref<Object_28> wheels;
    u8 unknown_730[0x1D0];
    s32 field_900;
    u8 unknown_904[0x2F0];
    Ref<Object_20> base;
};
static_assert(sizeof(Plane) == 0xBF8);
struct TakeoffTask {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(TakeoffTask) == 0x28);
struct Math {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Plane> plane_4;
    u8 unknown_8[0x4];
    Ref<GameTuning> gameTuning_C;
    u8 unknown_10[0x8];
    Ref<Object_23> field_18;
    Ref<Object_19> field_1C;
    u8 unknown_20[0x18];
    s32 field_38;
};
static_assert(sizeof(Object_18) == 0x3C);
struct Object_19 {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Object_19) == 0x44);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    u8 unknown_8[0xA8];
    float field_B0;
};
static_assert(sizeof(Object_20) == 0xB4);
struct Object_21 {
    u8 unknown_0[0x3C];
    Ref<Object_30> field_3C;
    u8 unknown_40[0x3C];
    Ref<Object_22> field_7C;
};
static_assert(sizeof(Object_21) == 0x80);
struct Object_22 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_22) == 0x60);
struct Object_23 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x7];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x7];
    float field_290;
    u8 field_294;
    u8 unknown_295[0x7];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x7];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0xC];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
};
static_assert(sizeof(Object_23) == 0x2DC);
struct Object_24 {
    u8 unknown_0[0x184];
    float field_184;
    Object_17 field_188;
    u8 unknown_190[0x118];
    float field_2A8;
    u8 unknown_2AC[0x4];
    float field_2B0;
    u8 unknown_2B4[0x228];
    float field_4DC;
};
static_assert(sizeof(Object_24) == 0x4E0);
struct PlaneClass {
    u8 unknown_0[0xA4];
    float field_A4;
    u8 unknown_A8[0x108];
    float yawRate;
};
static_assert(sizeof(PlaneClass) == 0x1B4);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector2f) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_28 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_28) == 0x3C);
struct GameTuning {
    u8 unknown_0[0x3CC];
    s32 fireFirst;
};
static_assert(sizeof(GameTuning) == 0x3D0);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
#pragma pack(pop)
}
