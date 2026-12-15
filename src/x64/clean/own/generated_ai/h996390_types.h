#pragma once
#include "../auto/auto_support.h"

namespace game::h996390 {
#pragma pack(push, 1)
struct BotCondition;
struct Object_2;

struct BotCondition {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(BotCondition) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
