// xai9bc960e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9bc960e {
#pragma pack(push, 1)
struct PilotBot;
struct BotStateMoveOnPathCircle;
struct BotStateRegistry;
struct BotStateFollow;
struct BotApproachMoveOnPath;
struct DebugDraw;
struct Object_7;
struct Object_8;
struct Object_9;
struct PilotCommand;
struct WeaponDirector;
struct Object_12;
struct Bot;
struct Object_14;
struct Object_15;
struct BotTaskMoveOnPath;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct PathObject;
struct Unit;

struct PilotBot {
    Ref<BotApproachMoveOnPath> botApproachMoveOnPath_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateMoveOnPathCircle {
    s32 field_0;
    PilotBot field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(BotStateMoveOnPathCircle) == 0x1C);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateFollow {
    s32 field_0;
    Ref<BotApproachMoveOnPath> botApproachMoveOnPath_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(BotStateFollow) == 0x18);
struct BotApproachMoveOnPath {
    u32 table;
    Ref<Unit> unit_4;
    Ref<Object_7> field_8;
    Ref<Object_18> field_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x20];
    BotStateRegistry field_40;
    u8 unknown_44[0x10];
    BotStateFollow field_54;
    BotStateFollow field_6C;
    u8 unknown_84[0x80];
    u8 items_104[25];
    u8 unknown_11D[0x3];
};
static_assert(sizeof(BotApproachMoveOnPath) == 0x120);
struct DebugDraw {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(DebugDraw) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x18C];
    float field_18C;
    u8 unknown_190[0xD8];
    s32 field_268;
};
static_assert(sizeof(Object_7) == 0x26C);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x20];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_12 {
    u8 unknown_0[0x670];
    float field_670;
};
static_assert(sizeof(Object_12) == 0x674);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct Object_14 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_14) == 0x54);
struct Object_15 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_15) == 0x54);
struct BotTaskMoveOnPath {
    s32 legWeight28;
    u8 unknown_4[0x30C];
    Ref<Object_17> field_310;
    u8 unknown_314[0xE4];
    u8 items_3F8[285];
    u8 unknown_515[0x3];
    float field_518;
    float field_51C;
};
static_assert(sizeof(BotTaskMoveOnPath) == 0x520);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_19) == 0x58);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct PathObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PathObject) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
#pragma pack(pop)
}
