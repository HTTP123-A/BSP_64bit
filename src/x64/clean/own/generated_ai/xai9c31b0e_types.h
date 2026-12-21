// xai9c31b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9c31b0e {
#pragma pack(push, 1)
struct TimeFreqPair;
struct BotApproachMoveTo;
struct BotStateRegistry;
struct BotStateFollow;
struct BotTaskMoveTo;
struct Object_6;
struct Object_7;
struct WeaponDirector;
struct CommandTarget;
struct Object_10;
struct ArchiveWriterRef;
struct Object_12;
struct Object_13;
struct BotApproach;
struct BotTaskMoveToForAttackMove;
struct BotTask;
struct MoveToTarget;
struct BotApproachTargetRef;
struct BotTaskDiveBombApproach;
struct Object_20;
struct Object_21;
struct Object_22;

struct TimeFreqPair {
    float period;
    float left;
};
static_assert(sizeof(TimeFreqPair) == 0x8);
struct BotApproachMoveTo {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_22> field_8;
    Ref<Object_7> field_C;
    u8 unknown_10[0x14];
    float field_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    u8 unknown_30[0x14];
    s32 field_44;
    float field_48;
    float field_4C;
    float field_50;
    TimeFreqPair field_54;
    u8 field_5C;
    u8 unknown_5D[0x3];
    float field_60;
    float distance_64;
    u8 unknown_68[0x4];
    float field_6C;
};
static_assert(sizeof(BotApproachMoveTo) == 0x70);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateFollow) == 0x4);
struct BotTaskMoveTo {
    u32 table;
    u8 unknown_4[0x308];
    u32 field_30C;
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE4];
    BotApproachMoveTo field_3F8;
    BotStateRegistry field_468;
    u8 unknown_46C[0x28];
    BotStateFollow field_494;
    u8 unknown_498[0xB0];
    float field_548;
    float field_54C;
};
static_assert(sizeof(BotTaskMoveTo) == 0x550);
struct Object_6 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_10) == 0x10);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_13) == 0x1C);
struct BotApproach {
    s32 field_0;
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotTaskMoveToForAttackMove {
    s32 field_0;
    u8 unknown_4[0x3F4];
    BotApproach field_3F8;
    u8 unknown_3FC[0x6C];
    s32 field_468;
};
static_assert(sizeof(BotTaskMoveToForAttackMove) == 0x46C);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct MoveToTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MoveToTarget) == 0x4);
struct BotApproachTargetRef {
    u8 unknown_0[0x41];
    u8 field_41;
    u8 unknown_42[0x6];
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
struct BotTaskDiveBombApproach {
    u8 unknown_0[0x14];
    Ref<Object_20> field_14;
    u8 unknown_18[0x18];
    BotApproachTargetRef field_30;
    u8 unknown_A4[0x24];
    float field_C8;
};
static_assert(sizeof(BotTaskDiveBombApproach) == 0xCC);
struct Object_20 {
    u8 unknown_0[0x2C];
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x20];
    float field_58;
    u8 unknown_5C[0x14];
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(Object_20) == 0x80);
struct Object_21 {
    u8 unknown_0[0x370];
    float field_370;
};
static_assert(sizeof(Object_21) == 0x374);
struct Object_22 {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(Object_22) == 0x26C);
#pragma pack(pop)
}
