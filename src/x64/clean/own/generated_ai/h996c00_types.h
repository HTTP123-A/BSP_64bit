#pragma once
#include "../auto/auto_support.h"

namespace game::h996c00 {
#pragma pack(push, 1)
struct BotConditionTimed;
struct BotCondition;

struct BotConditionTimed {
    u8 unknown_0[0x4];
    s32 field_4;
    float field_8;
};
static_assert(sizeof(BotConditionTimed) == 0xC);
struct BotCondition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotCondition) == 0x4);
#pragma pack(pop)
}
