#pragma once
#include "../auto/auto_support.h"

namespace game::h5052b0 {
#pragma pack(push, 1)
struct Object_1;

struct Object_1 {
    u8 unknown_0[0x10];
    String name;
    u8 unknown_18[0x4];
    u32 first;
    u32 last;
    u32 limit;
    u8 unknown_28[0x4];
};
static_assert(sizeof(Object_1) == 0x2C);
#pragma pack(pop)
}
