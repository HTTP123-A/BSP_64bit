// xships74bc20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships74bc20e {
#pragma pack(push, 1)
struct LandingShip;
struct UnitVehicleBase;

struct LandingShip {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandingShip) == 0x4);
struct UnitVehicleBase {
    u8 unknown_0[0x1198];
    s32 field_1198;
    s32 field_119C;
    s32 field_11A0;
};
static_assert(sizeof(UnitVehicleBase) == 0x11A4);
#pragma pack(pop)
}
