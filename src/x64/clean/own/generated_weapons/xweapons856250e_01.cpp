// xweapons856250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons856250e_calls.h"

namespace game::xweapons856250e {
namespace {
// 856250
TorpedoProjectile* function_856250(TorpedoProjectile* self, u32 arg1) {
    auto* torpedoProjectile = advance(self, -36);
    exe::TorpedoProjectile_Destruct(torpedoProjectile);
    if (arg1 & 1) exe::free(torpedoProjectile);
    return torpedoProjectile;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_856250), "auto_weapons", "function_856250", GAME_MEMBER(function_856250)},
};
const bool installed = install(rows);
}  // namespace
}
