#pragma once
#include "../auto/auto_support.h"

namespace game::h9c2920 {
#pragma pack(push, 1)
struct BotTaskMoveTo;

struct BotTaskMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskMoveTo) == 0x4);
#pragma pack(pop)
}
