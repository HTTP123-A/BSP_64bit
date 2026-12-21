#pragma once
#include "../auto/auto_support.h"

namespace game::shared_containers_heap_adjust {
#pragma pack(push, 1)
struct Found {                                                            // one entry of a heap ordered by rank
    s32 field_0;
    s32 field_4;
    String name;
    s32 field_10;
    u8 unknown_14[0x4];                                                   // never copied
    s32 rest[12];
    s32 rank;
    s32 field_4C;
};
static_assert(sizeof(Found) == 0x50);
#pragma pack(pop)
}
