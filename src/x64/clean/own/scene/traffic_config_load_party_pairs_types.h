#pragma once
#include "../auto/auto_support.h"

namespace game::scene_traffic_config_load_party_pairs {
#pragma pack(push, 1)
struct LuaState {
    u8 unknown_0[1224];
};
struct LuaObject {
    u8 unknown_0[0x14];
};
struct StringMap {
    s32 unknown_0[3];
};
struct TrafficGroups {
    s32 vtable;
    s32 field_4;
    s32 field_8;
    s32 allocator;                                                        // list
    s32 groups;
    s32 groupCount;
    float field_18;
    float field_1C;
};
struct TrafficConfig {
    u8 unknown_0[0x8];
    Ref<TrafficGroups> groups;
    s32 field_C;
    u8 unknown_10[0x30];
    StringMap soldierPairs;
    StringMap vehiclePairs;
};
#pragma pack(pop)
}
