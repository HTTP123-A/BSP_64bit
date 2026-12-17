#pragma once
#include "../auto/auto_support.h"

namespace game::physics_mit_pool_allocator_532_128_allocate {
#pragma pack(push, 1)
struct Object_1;

struct Object_1 {
    u8 items_0[536];
    u8 unknown_218[0x109E8];
    u16 items_10C00[1];
    u8 unknown_10C02[0xFE];
    u16 field_10D00;
    u8 unknown_10D02[0x2];
};
static_assert(sizeof(Object_1) == 0x10D04);
#pragma pack(pop)
}
