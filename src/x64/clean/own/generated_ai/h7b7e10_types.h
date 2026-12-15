#pragma once
#include "../auto/auto_support.h"

namespace game::h7b7e10 {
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
