#pragma once
#include "../auto/auto_support.h"

namespace game::h778860 {
#pragma pack(push, 1)
struct Unit;
struct WeaponDirector;

struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
#pragma pack(pop)
}
