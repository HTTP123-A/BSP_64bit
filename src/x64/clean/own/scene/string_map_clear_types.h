#pragma once
#include "../auto/auto_support.h"

namespace game::scene_string_map_clear {
#pragma pack(push, 1)
struct StringMapNode {
    String key;
    s32 valueLength;
    s32 value;
    u8 unknown_10[0x4];
    Ref<StringMapNode> next;
    u32 block;
};
static_assert(sizeof(StringMapNode) == 0x1C);
struct NodeBlock {                                                        // the nodes come in blocks; behind them the numbers of the free ones
    StringMapNode nodes[1024];
    u16 freeNodes[1024];
    u16 freeCount;
};
struct StringMap {
    Ref<StringMapNode> buckets[4096];
    s32 count;
};
#pragma pack(pop)
}
