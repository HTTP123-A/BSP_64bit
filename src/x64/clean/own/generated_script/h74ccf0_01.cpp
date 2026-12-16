// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h74ccf0_calls.h"

namespace game::h74ccf0 {
namespace {
// 74CCF0
void LandVehicle_InitLuaAndDevices(LandVehicle* self) {
    exe::MissionEntity_AttachLuaSelfWithResourceUsage(self);
    exe::Unit_InstantiateClassDevices(self, 0, 1, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LandVehicle_InitLuaAndDevices), "auto_script", "LandVehicle_InitLuaAndDevices", GAME_MEMBER(LandVehicle_InitLuaAndDevices)},
};
const bool installed = install(rows);
}  // namespace
}
