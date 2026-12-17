#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_land_destruct_body {
#pragma pack(push, 1)
struct LandingApproach;
struct BotTaskLand;
struct Unit;
struct AirOps;

struct LandingApproach {
    s32 field_0;
};
static_assert(sizeof(LandingApproach) == 0x4);
struct BotTaskLand {
    s32 field_0;
    u8 unknown_4[0x3F4];
    LandingApproach field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0xB0];
    s32 field_4B0;
};
static_assert(sizeof(BotTaskLand) == 0x4B4);
struct Unit {
    u8 unknown_0[0x9D4];
    Ref<AirOps> squadron;
};
static_assert(sizeof(Unit) == 0x9D8);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
#pragma pack(pop)
}
