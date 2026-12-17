#pragma once
#include "../auto/auto_support.h"

namespace game::shared_name_map_contains {
#pragma pack(push, 1)
struct NameMap {
    u32 table;
};
struct Walker {                                                           // 94D050 destroys it
    u32 tables[2];
    u8 unknown_8[8];
    Ref<void> owned;
};
static_assert(sizeof(Walker) == 0x14);
struct MapIterator {
    u32 table;
    Walker walker;
};
static_assert(sizeof(MapIterator) == 0x18);
#pragma pack(pop)
}
