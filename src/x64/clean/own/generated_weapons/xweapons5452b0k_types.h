// xweapons5452b0k_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons5452b0k {
#pragma pack(push, 1)
struct HudWeaponGroupScreen;
struct CameraMover;

struct HudWeaponGroupScreen {
    u8 unknown_0[0x2C];
    Ref<CameraMover> cameraMover_2C;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x30);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
#pragma pack(pop)
}
