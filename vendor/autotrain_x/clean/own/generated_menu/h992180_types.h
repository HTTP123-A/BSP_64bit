#pragma once
#include "../auto/auto_support.h"

namespace game::h992180 {
#pragma pack(push, 1)
struct Hardware {
    u8 unknown_0[0x30];
    u32 processorSpeed;
    char processorName[0x4];
};
static_assert(sizeof(Hardware) == 0x38);
struct CharVector {
    u32 unknown_0;
    u32 first;
    u32 last;
    u32 room;
};
static_assert(sizeof(CharVector) == 0x10);
#pragma pack(pop)
}
