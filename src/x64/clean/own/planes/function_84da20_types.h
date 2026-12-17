#pragma once
#include "../auto/auto_support.h"

namespace game::planes_function_84da20 {
#pragma pack(push, 1)
struct PlaneSquadronCommandBlock;
struct Object_2;

struct PlaneSquadronCommandBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadronCommandBlock) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
#pragma pack(pop)
}
