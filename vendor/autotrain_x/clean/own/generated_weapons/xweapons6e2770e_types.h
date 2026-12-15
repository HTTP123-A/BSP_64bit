// xweapons6e2770e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e2770e {
#pragma pack(push, 1)
struct BombProjectile;
struct DepthChargeProjectile;

struct BombProjectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BombProjectile) == 0x4);
struct DepthChargeProjectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DepthChargeProjectile) == 0x4);
#pragma pack(pop)
}
