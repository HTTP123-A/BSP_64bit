#pragma once
#include "../auto/auto_support.h"

namespace game::h7ed260 {
#pragma pack(push, 1)
struct Unit {
    u8 unknown_0[0x9D0];
    s32 formationIndex;
    u8 unknown_9D4[0x4];
    s32 squadronIndex;
};
static_assert(sizeof(Unit) == 0x9DC);
struct PlaneSquadron {
    u8 unknown_0[0x3CC];
    s32 planeCount;
    Ref<Unit> planes[5];
};
static_assert(sizeof(PlaneSquadron) == 0x3E4);
#pragma pack(pop)
}
