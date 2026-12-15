#pragma once
#include "../auto/auto_support.h"

namespace game::h5c5860 {
#pragma pack(push, 1)
struct MissionTree {
    u8 unknown_0[0x4];
};
struct NameVector {
    u8 unknown_0[0x4];
    u32 first;
    u32 last;
    u32 end;
};
#pragma pack(pop)
}
