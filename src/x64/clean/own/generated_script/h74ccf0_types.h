#pragma once
#include "../auto/auto_support.h"

namespace game::h74ccf0 {
#pragma pack(push, 1)
struct LandVehicle;

struct LandVehicle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandVehicle) == 0x4);
#pragma pack(pop)
}
