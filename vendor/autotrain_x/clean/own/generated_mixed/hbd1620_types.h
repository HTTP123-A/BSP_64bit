#pragma once
#include "../auto/auto_support.h"

namespace game::hbd1620 {
#pragma pack(push, 1)
struct Object_2;
struct GameAllocator;
struct Object_3;

struct Object_2 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct GameAllocator {
    u8 unknown_0[0xB89A98];
    Object_2 field_B89A98;
};
static_assert(sizeof(GameAllocator) == 0xB89AB4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
