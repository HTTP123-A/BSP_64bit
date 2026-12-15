#pragma once
#include "../auto/auto_support.h"

namespace game::h687800 {
#pragma pack(push, 1)
struct MultiMenu;

struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
#pragma pack(pop)
}
