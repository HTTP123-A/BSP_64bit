// xships6d0d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6d0d40e {
#pragma pack(push, 1)
struct AirField;
struct UnitTickableEntity;
struct Battleship;

struct AirField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirField) == 0x4);
struct UnitTickableEntity {
    u8 unknown_0[0x360];
    s32 field_360;
};
static_assert(sizeof(UnitTickableEntity) == 0x364);
struct Battleship {
    u8 unknown_0[0x4A4];
    s32 field_4A4;
};
static_assert(sizeof(Battleship) == 0x4A8);
#pragma pack(pop)
}
