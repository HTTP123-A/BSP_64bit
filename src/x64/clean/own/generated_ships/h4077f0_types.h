#pragma once
#include "../auto/auto_support.h"

namespace game::h4077f0 {
#pragma pack(push, 1)
struct Object_1 {
    struct { u8 bytes[40]; } blocks[128];
    u16 free[128];                                                        // numbers of the free blocks
    u16 freeCount;
    u8 unknown_1502[0x2];
};
static_assert(sizeof(Object_1) == 0x1504);
struct PageList {
    Ref<Ref<Object_1>> pages;
    s32 count, capacity;
    s32 current;                                                          // the page with a free block, -1: none known
};
#pragma pack(pop)
}
