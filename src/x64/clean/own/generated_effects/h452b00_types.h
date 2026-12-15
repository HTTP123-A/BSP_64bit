#pragma once
#include "../auto/auto_support.h"

namespace game::h452b00 {
#pragma pack(push, 1)
struct LensFlare {
    u32 table;
    float brightness;
    float size;
    u8 unknown_C[0x10];
    float power;
};
static_assert(sizeof(LensFlare) == 0x20);
#pragma pack(pop)
}
