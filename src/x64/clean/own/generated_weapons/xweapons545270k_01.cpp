// xweapons545270k_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons545270k_calls.h"

namespace game::xweapons545270k {
namespace {
// 545270
void HudWeaponGroupScreen_ResetOrbitCamera(HudWeaponGroupScreen* self) {
    auto* entries = self->entries.get();
    if (entries) exe::CameraMover_OrbitTargetFromYaw(entries, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_HudWeaponGroupScreen_ResetOrbitCamera), "auto_weapons", "HudWeaponGroupScreen_ResetOrbitCamera", GAME_MEMBER(HudWeaponGroupScreen_ResetOrbitCamera)},
};
const bool installed = install(rows);
}  // namespace
}
