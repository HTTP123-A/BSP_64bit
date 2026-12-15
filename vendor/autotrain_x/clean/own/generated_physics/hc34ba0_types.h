#pragma once
#include "../auto/auto_support.h"

namespace game::hc34ba0 {
#pragma pack(push, 1)
struct DYN;
struct Object_2;

struct DYN {
    s32 field_0;
};
static_assert(sizeof(DYN) == 0x4);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
