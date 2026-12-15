// xai9bd280e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9bd280e {
#pragma pack(push, 1)
struct BotApproachMoveOnPath;
struct BotStateRegistry;
struct BotStateFollow;
struct BotTaskMoveOnPath;
struct EntityPose;
struct WeaponDirector;
struct CommandTarget;
struct Object_8;
struct PathCursor;
struct Vector2f;
struct Object_11;
struct Object_12;
struct BotPathLegManager;
struct Object_14;
struct BotStateMoveTo;
struct BotStateLevelBombMoveTo;
struct Object_17;

struct BotApproachMoveOnPath {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<EntityPose> entityPose_C;
    u8 unknown_10[0x18];
    float field_28;
    float field_2C;
    float field_30;
    Vec3 field_34;
};
static_assert(sizeof(BotApproachMoveOnPath) == 0x40);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotTaskMoveOnPath {
    s32 legWeight28;
    u8 unknown_4[0x308];
    u32 field_30C;
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE4];
    BotApproachMoveOnPath field_3F8;
    BotStateRegistry field_438;
    u8 unknown_43C[0x28];
    BotStateFollow field_464;
    u8 unknown_468[0xB0];
    float field_518;
    float field_51C;
};
static_assert(sizeof(BotTaskMoveOnPath) == 0x520);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 field_FC;
    u8 unknown_108[0x28C];
    float field_394;
    u8 unknown_398[0x15];
    u8 field_3AD;
    u8 unknown_3AE[0x2];
};
static_assert(sizeof(EntityPose) == 0x3B0);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct PathCursor {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(PathCursor) == 0x58);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_11 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_12) == 0x58);
struct BotPathLegManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotPathLegManager) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_14) == 0x1C);
struct BotStateMoveTo {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(BotStateMoveTo) == 0x3C);
struct BotStateLevelBombMoveTo {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(BotStateLevelBombMoveTo) == 0x18);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
