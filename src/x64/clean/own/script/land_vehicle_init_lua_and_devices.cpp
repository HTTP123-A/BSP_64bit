// by hand: fix_rest, 15.12.2026; the judge: proven
#include "land_vehicle_init_lua_and_devices_calls.h"

namespace game::script_land_vehicle_init_lua_and_devices {
namespace {
// 74CCF0
void LandVehicle_InitLuaAndDevices(LandVehicle* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    exe::Unit_InstantiateClassDevices(self, 0, 1, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LandVehicle_InitLuaAndDevices), "script_land_vehicle_init_lua_and_devices", "LandVehicle_InitLuaAndDevices", GAME_MEMBER(LandVehicle_InitLuaAndDevices)},
};
const bool installed = install(rows);
}  // namespace
}
