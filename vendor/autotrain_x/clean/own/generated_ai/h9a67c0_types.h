#pragma once
#include "../auto/auto_support.h"

namespace game::h9a67c0 {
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
