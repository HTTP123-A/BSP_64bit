// xweapons545270k_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons545270k {
#pragma pack(push, 1)
struct HudWeaponGroupScreen;
struct CameraMover;

struct HudWeaponGroupScreen {
    u8 unknown_0[0x20];
    Ref<CameraMover> entries;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x24);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
#pragma pack(pop)
}
