#pragma once
#include "../auto/auto_support.h"

namespace game::hb75c10 {
#pragma pack(push, 1)
struct AnimKey {
    u8 unknown_0[0x8];
    float time;
    u8 unknown_C[0x1C];
};
static_assert(sizeof(AnimKey) == 0x28);
#pragma pack(pop)
}
