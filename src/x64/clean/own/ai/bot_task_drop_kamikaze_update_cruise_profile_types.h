#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_drop_kamikaze_update_cruise_profile {
#pragma pack(push, 1)
struct BotApproachDropKamikaze;
struct BotTaskDropKamikaze;
struct Unit;
struct Object_4;
struct GameTuning;

struct BotApproachDropKamikaze {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachDropKamikaze) == 0x4);
struct Evasion {        // two countdowns; below 0 they are wound up again, unless somebody holds them
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x6];
    float field_18;
    float field_1C;
    u8 unknown_20[0xD];
    u8 field_2D;
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
};
static_assert(sizeof(Evasion) == 0x32);
struct Bot_9AE9D0 {
    u8 unknown_0[0x37C];
    Evasion field_37C;
};
struct BotTaskDropKamikaze {
    u8 unknown_0[0x3F8];
    BotApproachDropKamikaze field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Bot_9AE9D0> field_404;
    u8 unknown_408[0x14];
    float field_41C;
    u8 unknown_420[0x84];
    float field_4A4;
    float field_4A8;
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x4AC);
struct Unit {
    float vtable;
    u8 unknown_4[0xC];
    u8 icon;
    u8 unknown_11[0xB];
    float paletteModelsRemaining;
    u8 unknown_20[0xE];
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Unit) == 0x34);
struct Object_4 {
    u8 unknown_0[0x45C];
    float field_45C;
    float field_460;
};
static_assert(sizeof(Object_4) == 0x464);
struct GameTuning {
    u8 unknown_0[0x4];
    float closeToCameraDist;
    u8 unknown_8[0x9];
    u8 field_11;
    u8 unknown_12[0x6];
    float deathModeChancesSpinning;
    u8 unknown_1C[0x11];
    u8 field_2D;
    u8 unknown_2E[0x3];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(GameTuning) == 0x34);
#pragma pack(pop)
}
