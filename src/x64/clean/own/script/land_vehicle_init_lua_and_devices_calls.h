#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "land_vehicle_init_lua_and_devices_types.h"

namespace game::script_land_vehicle_init_lua_and_devices {

namespace exe {
inline s32 MissionEntity_AttachLuaSelfWithResourceUsage(Word self) { return callVia<s32>(k3_0077E830, game::exe::fn::script::BSP_MissionEntity_AttachLuaSelfWithResourceUsage, self); }
inline bool Unit_InstantiateClassDevices(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_0095A880, game::exe::fn::planes::addDevices, self, {a1, a2, a3}); }
}
}
