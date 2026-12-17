#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_make_torpedo {
#pragma pack(push, 1)
struct BotTask;
struct BotTaskTorpedo;

struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskTorpedo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskTorpedo) == 0x4);
#pragma pack(pop)
}
