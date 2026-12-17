#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_move_on_path_destroy {
#pragma pack(push, 1)
struct BotApproachMoveOnPath;
struct BotTaskMoveOnPath;

struct BotApproachMoveOnPath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachMoveOnPath) == 0x4);
struct BotTaskMoveOnPath {
    u8 unknown_0[0x3F8];
    BotApproachMoveOnPath field_3F8;
};
static_assert(sizeof(BotTaskMoveOnPath) == 0x3FC);
#pragma pack(pop)
}
