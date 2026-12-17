#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_depth_charge_destruct_body {
#pragma pack(push, 1)
struct BotTaskDepthCharge;

struct BotApproachDepthCharge {
    u8 unknown_0[0x4];
};
struct BotTaskDepthCharge {
    u8 unknown_0[0x3F8];
    BotApproachDepthCharge approach;
};
static_assert(sizeof(BotTaskDepthCharge) == 0x3FC);
#pragma pack(pop)
}
