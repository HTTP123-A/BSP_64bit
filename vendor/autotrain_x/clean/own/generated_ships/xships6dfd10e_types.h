// xships6dfd10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships6dfd10e {
#pragma pack(push, 1)
struct Battleship;

struct Battleship {
    u8 unknown_0[0x72C];
    u32 field_72C;
};
static_assert(sizeof(Battleship) == 0x730);
#pragma pack(pop)
}
