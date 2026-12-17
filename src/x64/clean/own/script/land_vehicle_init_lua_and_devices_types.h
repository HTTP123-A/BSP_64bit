#pragma once
#include "../auto/auto_support.h"

namespace game::script_land_vehicle_init_lua_and_devices {
#pragma pack(push, 1)
struct LandVehicle;

struct LandVehicle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandVehicle) == 0x4);
#pragma pack(pop)
}
