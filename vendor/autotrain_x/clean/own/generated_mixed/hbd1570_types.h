#pragma once
#include "../auto/auto_support.h"

namespace game::hbd1570 {
#pragma pack(push, 1)
struct Object_2;
struct GameAllocator;

struct Object_2 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct GameAllocator {
    s32 field_0;
    u8 unknown_4[0xB89A90];
    s32 field_B89A94;
    Object_2 field_B89A98;
};
static_assert(sizeof(GameAllocator) == 0xB89AB4);
#pragma pack(pop)
}
