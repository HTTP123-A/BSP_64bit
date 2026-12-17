#pragma once
#include "../auto/auto_support.h"

namespace game::net_x_live_system_startup {
#pragma pack(push, 1)
struct Node { Ref<Node> next, before; };
struct NodeList {                                                         // std::list
    Ref<Node> head;
    s32 count;
    u32 allocator;
};
struct XLiveSystem {
    u8 unknown_0[0x9C];
    u8 field_9C[64];
    u8 unknown_DC[0x10];
    u8 field_EC;
    u8 unknown_ED[0x1AE8];
    u8 field_1BD5;
    u8 unknown_1BD6[0x486];
    s32 field_205C;
    s32 field_2060;
    u8 unknown_2064[0x4];
    NodeList lists[4];
    u8 unknown_2098[0x178];
    s32 field_2210;
};
static_assert(sizeof(XLiveSystem) == 0x2214);
#pragma pack(pop)
}
