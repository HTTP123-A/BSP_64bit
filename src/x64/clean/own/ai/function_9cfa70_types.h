#pragma once
#include "../auto/auto_support.h"

namespace game::ai_function_9cfa70 {
#pragma pack(push, 1)
struct TakeoffTask;
struct BotTaskTakeoff;

struct TakeoffTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TakeoffTask) == 0x4);
struct BotTaskTakeoff {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskTakeoff) == 0x4);
#pragma pack(pop)
}
