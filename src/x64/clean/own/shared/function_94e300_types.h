#pragma once
#include "../auto/auto_support.h"

namespace game::shared_function_94e300 {
#pragma pack(push, 1)
struct TOrderedMap_PBDVZString_iostdnet;
struct ZMemoryPooledObject_iostdnet;
struct TOrderedMapElement_PBDVZString_iostdnet;

struct TOrderedMap_PBDVZString_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TOrderedMap_PBDVZString_iostdnet) == 0x4);
struct ZMemoryPooledObject_iostdnet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ZMemoryPooledObject_iostdnet) == 0x4);
struct TOrderedMapElement_PBDVZString_iostdnet {
    s32 field_0;
    u8 unknown_4[0x4];
    ZMemoryPooledObject_iostdnet field_8;
};
static_assert(sizeof(TOrderedMapElement_PBDVZString_iostdnet) == 0xC);
#pragma pack(pop)
}
