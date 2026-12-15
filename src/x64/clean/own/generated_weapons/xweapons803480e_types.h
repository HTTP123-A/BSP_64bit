// xweapons803480e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons803480e {
#pragma pack(push, 1)
struct RapidTurningGun;
struct Object_2;

struct RapidTurningGun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RapidTurningGun) == 0x4);
struct Object_2 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xF];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_2) == 0x24);
#pragma pack(pop)
}
