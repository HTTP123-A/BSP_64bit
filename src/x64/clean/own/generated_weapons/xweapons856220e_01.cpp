// xweapons856220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons856220e_calls.h"

namespace game::xweapons856220e {
namespace {
// 856220
TorpedoProjectile* function_856220(TorpedoProjectile* self, u32 arg1) {
    auto* torpedoProjectile = advance(self, -784);
    exe::TorpedoProjectile_Destruct(torpedoProjectile);
    if (arg1 & 1) exe::free(torpedoProjectile);
    return torpedoProjectile;
}

// 856230
TorpedoProjectile* function_856230(TorpedoProjectile* self, u32 arg1) {
    auto* torpedoProjectile = advance(self, -16);
    exe::TorpedoProjectile_Destruct(torpedoProjectile);
    if (arg1 & 1) exe::free(torpedoProjectile);
    return torpedoProjectile;
}

// 856240
TorpedoProjectile* function_856240(TorpedoProjectile* self, u32 arg1) {
    auto* torpedoProjectile = advance(self, -996);
    exe::TorpedoProjectile_Destruct(torpedoProjectile);
    if (arg1 & 1) exe::free(torpedoProjectile);
    return torpedoProjectile;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_856220), "auto_weapons", "function_856220", GAME_MEMBER(function_856220)},
    {EXE_ROW(fn::weapons::function_856230), "auto_weapons", "function_856230", GAME_MEMBER(function_856230)},
    {EXE_ROW(fn::weapons::function_856240), "auto_weapons", "function_856240", GAME_MEMBER(function_856240)},
};
const bool installed = install(rows);
}  // namespace
}
