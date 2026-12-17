#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_depth_charge_done_tick {
#pragma pack(push, 1)
struct Vec2;
struct SideInfo;
struct Unit;
struct PlaneClass;
struct PilotCommand;
struct Bot;
struct PilotControl;
struct GameTuning;
struct BotApproachDepthCharge;
struct BotStateDepthChargeDone;
struct Vec2 {
    float x, z;
};
static_assert(sizeof(Vec2) == 0x8);
struct SideInfo {
    u8 field_0;
    u8 unknown_1[7];
};
struct Unit {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
    u8 unknown_108[0x8B9];
    SideInfo sides[1];
    u8 unknown_9C9[0x3];
};
static_assert(sizeof(Unit) == 0x9CC);
struct PlaneClass {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(PlaneClass) == 0x26C);
struct PilotCommand {
    u8 unknown_0[0x2BC];
    float field_2BC;
    float heading;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    s32 field_2D0;
};
static_assert(sizeof(PilotCommand) == 0x2D4);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct PilotControl {
    u8 unknown_0[0x3D0];
    Ref<Unit> leader;
};
static_assert(sizeof(PilotControl) == 0x3D4);
struct GameTuning {
    u8 unknown_0[0x4A8];
    float field_4A8;
    u8 unknown_4AC[0x1C0];
    float field_66C;
};
static_assert(sizeof(GameTuning) == 0x670);
struct BotApproachDepthCharge {
    u8 unknown_0[0x4];
    Ref<Unit> unit;
    Ref<PlaneClass> planeClass;
    Ref<PilotControl> control;
    u8 unknown_10[0x8];
    Ref<PilotCommand> command;
    Ref<Bot> bot;
    u8 unknown_20[0x4];
    float field_24;
    u8 unknown_28[0x4];
    s32 charges;
    u8 unknown_30[0x20];
    float turn;
    u8 unknown_54[0x4];
    float field_58;
    float field_5C;
    float field_60;
    u8 unknown_64[0x4];
    float turnSize;
    u8 unknown_6C[0xA];
    u8 field_76;
    u8 unknown_77[0x1];
    s32 field_78;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x7C);
struct BotStateDepthChargeDone {
    u8 unknown_0[0x4];
    Ref<BotApproachDepthCharge> approach;
    u8 unknown_8[0x84];
    float speedShare;
    u8 unknown_90[0x8];
    float nextRelease;
    s32 chargesLeft;
};
static_assert(sizeof(BotStateDepthChargeDone) == 0xA0);
#pragma pack(pop)
}
