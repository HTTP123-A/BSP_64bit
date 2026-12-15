// xai9bc110e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9bc110e {
#pragma pack(push, 1)
struct BotTaskBarrelRoll;
struct BotTaskSplitS;
struct BotTaskLeaveAlone;
struct BotTaskTightTurn;
struct BotTaskFlikFlak;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_9;
struct CharacterString;
struct PilotBot;
struct BotApproachMoveOnPath;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;

struct BotTaskBarrelRoll {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskBarrelRoll) == 0x4);
struct BotTaskSplitS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskSplitS) == 0x4);
struct BotTaskLeaveAlone {
    u8 unknown_0[0x27C];
    float field_27C;
    u8 field_280;
    u8 unknown_281[0x2B];
    float field_2AC;
    u8 field_2B0;
    u8 unknown_2B1[0xF];
    float field_2C0;
    u8 unknown_2C4[0x4];
    float field_2C8;
    u8 unknown_2CC[0x4];
    s32 field_2D0;
    s32 field_2D4;
    u8 unknown_2D8[0x4];
    s32 field_2DC;
    u8 unknown_2E0[0x14];
    Ref<Object_6> field_2F4;
    u8 unknown_2F8[0x4C];
    float field_344;
    u8 unknown_348[0xC];
    float field_354;
    u8 unknown_358[0xA0];
    Ref<Object_18> field_3F8;
    s32 field_3FC;
    s32 field_400;
    s32 field_404;
    float field_408;
    s32 field_40C;
    s32 field_410;
    u16 field_414;
    u8 unknown_416[0x2];
};
static_assert(sizeof(BotTaskLeaveAlone) == 0x418);
struct BotTaskTightTurn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskTightTurn) == 0x4);
struct BotTaskFlikFlak {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskFlikFlak) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_6 {
    u8 unknown_0[0x72C];
    Object_7 field_72C;
    u8 unknown_730[0x1D0];
    s32 field_900;
    u8 unknown_904[0xD4];
    s32 field_9D8;
    u8 unknown_9DC[0x8];
    s32 field_9E4;
    s32 field_9E8;
    s32 field_9EC;
    s32 field_9F0;
    s32 field_9F4;
    s32 field_9F8;
    u8 unknown_9FC[0x3F8];
    Ref<Object_9> field_DF4;
};
static_assert(sizeof(Object_6) == 0xDF8);
struct Object_8 {
    u8 unknown_0[0x37C];
    s32 field_37C;
    u8 unknown_380[0x1C0];
    s32 field_540;
    u8 unknown_544[0x54];
    float field_598;
};
static_assert(sizeof(Object_8) == 0x59C);
struct Object_9 {
    u8 unknown_0[0x80];
    float field_80;
};
static_assert(sizeof(Object_9) == 0x84);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    u32 field_1C;
    s32 field_20;
    u8 unknown_24[0xC];
    s32 field_30;
    u32 field_34;
};
static_assert(sizeof(CharacterString) == 0x38);
struct PilotBot {
    Ref<Object_15> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachMoveOnPath {
    s32 field_0;
    PilotBot field_4;
    u8 unknown_8[0x24];
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(BotApproachMoveOnPath) == 0x40);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0xC];
    Ref<Object_17> field_C;
    u8 unknown_10[0x8];
    Ref<Object_16> field_18;
};
static_assert(sizeof(Object_15) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x26C];
    u8 field_26C;
    u8 unknown_26D[0x43];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x20];
    s32 field_2D8;
};
static_assert(sizeof(Object_16) == 0x2DC);
struct Object_17 {
    u8 unknown_0[0x3A0];
    float field_3A0;
};
static_assert(sizeof(Object_17) == 0x3A4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
