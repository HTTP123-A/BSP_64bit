#pragma once
#include "../auto/auto_support.h"

namespace game::scene_function_496720 {
#pragma pack(push, 1)
struct BitIterator {
    s32 container;
    s32 word;
    s32 bit;
};
static_assert(sizeof(BitIterator) == 0xC);
#pragma pack(pop)
}
