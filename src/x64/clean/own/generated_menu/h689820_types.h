#pragma once
#include "../auto/auto_support.h"

namespace game::h689820 {
#pragma pack(push, 1)
struct OptionsMenu;

struct OptionsMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OptionsMenu) == 0x4);
#pragma pack(pop)
}
