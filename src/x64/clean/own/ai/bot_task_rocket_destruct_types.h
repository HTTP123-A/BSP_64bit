#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_rocket_destruct {
#pragma pack(push, 1)
struct BotTaskRocket;

struct BotApproachRocket {
    u8 unknown_0[0x4];
};
struct BotTaskRocket {
    u8 unknown_0[0x3F8];
    BotApproachRocket approach;
};
static_assert(sizeof(BotTaskRocket) == 0x3FC);
#pragma pack(pop)
}
