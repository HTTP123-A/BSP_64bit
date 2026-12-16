// xweapons5452b0k_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons5452b0k_calls.h"

namespace game::xweapons5452b0k {
namespace {
// 5452B0
void HudWeaponGroupScreen_OrbitCamera(HudWeaponGroupScreen* self, float x1) {
    auto* cameraMover_2C = self->cameraMover_2C.get();
    if (cameraMover_2C) exe::CameraMover_OrbitTargetFromYaw(cameraMover_2C, x1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_HudWeaponGroupScreen_OrbitCamera), "auto_weapons", "HudWeaponGroupScreen_OrbitCamera", GAME_MEMBER(HudWeaponGroupScreen_OrbitCamera)},
};
const bool installed = install(rows);
}  // namespace
}
