#pragma once
#include "../auto/auto_support.h"

namespace game::net_multi_menu_apply_pending_interface {
#pragma pack(push, 1)
struct MultiMenu;

struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
#pragma pack(pop)
}
