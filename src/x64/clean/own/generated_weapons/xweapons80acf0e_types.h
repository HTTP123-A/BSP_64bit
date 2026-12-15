// xweapons80acf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons80acf0e {
#pragma pack(push, 1)
struct ObserverLink;
struct RocketProjectile;

struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct RocketProjectile {
    u8 unknown_0[0x468];
    ObserverLink field_468;
};
static_assert(sizeof(RocketProjectile) == 0x46C);
#pragma pack(pop)
}
