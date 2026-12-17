#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_support_manager_unit_slot_kind {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;

struct Object_1 {
    u8 unknown_0[0x8];
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
