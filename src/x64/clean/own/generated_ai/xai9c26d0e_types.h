// xai9c26d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9c26d0e {
#pragma pack(push, 1)
struct BotApproach;
struct BotStateMoveToCircle;
struct Object_3;
struct BotApproachMoveTo;
struct PlaneClass;
struct PilotCommand;
struct Object_7;
struct Object_8;
struct Bot;
struct FollowObserverMember;
struct BotStateFollow;
struct BotStateRegistry;
struct BotTaskMoveTo;
struct Object_15;
struct BotStateMoveTo;
struct Observer;
struct BotState;
struct Object_18;
struct ArchiveReaderRef;
struct Object_19;
struct BotStateDogfightMoveTo;
struct Object_22;
struct Object_23;

struct BotApproach {
    Ref<BotApproachMoveTo> botApproachMoveTo_0;
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotStateMoveToCircle {
    u8 unknown_0[0x4];
    BotApproach field_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(BotStateMoveToCircle) == 0x1C);
struct Object_3 {
    float field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct BotApproachMoveTo {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<PlaneClass> planeClass_8;
    u8 unknown_C[0xC];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x4C];
    float field_6C;
};
static_assert(sizeof(BotApproachMoveTo) == 0x70);
struct PlaneClass {
    u8 unknown_0[0x18C];
    float cruiseSpeed;
    u8 unknown_190[0xD8];
    float field_268;
};
static_assert(sizeof(PlaneClass) == 0x26C);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_7 {
    u8 unknown_0[0xC25];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(Object_7) == 0xC28);
struct Object_8 {
    u8 unknown_0[0x380];
    u32 field_380;
    u8 unknown_384[0x2EC];
    float field_670;
};
static_assert(sizeof(Object_8) == 0x674);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct FollowObserverMember {
    s32 field_0;
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotStateFollow {
    s32 field_0;
    Ref<BotTaskMoveTo> botTaskMoveTo_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    FollowObserverMember field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 unknown_29[0x3];
    s32 field_2C;
    u8 unknown_30[0x3C];
    Ref<void> field_6C;
    float field_70;
    float field_74;
    u8 unknown_78[0xC];
    u8 field_84;
    u8 field_85;
    u8 unknown_86[0x2];
    float field_88;
    float field_8C;
};
static_assert(sizeof(BotStateFollow) == 0x90);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotTaskMoveTo {
    s32 field_0;
    u8 unknown_4[0x6C];
    BotStateRegistry field_70;
    u8 unknown_74[0x10];
    BotStateFollow field_84;
    u8 unknown_114[0x20];
    u8 items_134[25];
    u8 unknown_14D[0x3];
};
static_assert(sizeof(BotTaskMoveTo) == 0x150);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_15) == 0x14);
struct BotStateMoveTo {
    s32 widgets;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 items_18[17];
    u8 unknown_29[0x3];
    Ref<Observer> observer_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(BotStateMoveTo) == 0x3C);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct BotState {
    s32 field_0;
    Ref<Observer> observer_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 items_18[17];
    u8 unknown_29[0x3];
    Ref<Observer> observer_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
};
static_assert(sizeof(BotState) == 0x3C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_19 {
    Ref<Observer> observer_0;
    ArchiveReaderRef field_4;
    s32 field_8;
    Ref<Object_18> field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct BotStateDogfightMoveTo {
    s32 field_0;
    u8 unknown_4[0x14];
    s32 field_18;
};
static_assert(sizeof(BotStateDogfightMoveTo) == 0x1C);
struct Object_22 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_22) == 0x54);
struct Object_23 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_23) == 0x54);
#pragma pack(pop)
}
