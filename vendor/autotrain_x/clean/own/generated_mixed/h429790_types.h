#pragma once
#include "../auto/auto_support.h"

namespace game::h429790 {
#pragma pack(push, 1)
struct BitCursor;

struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
#pragma pack(pop)
}
