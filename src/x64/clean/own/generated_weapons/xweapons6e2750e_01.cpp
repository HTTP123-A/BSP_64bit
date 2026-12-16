// xweapons6e2750e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e2750e_calls.h"

namespace game::xweapons6e2750e {
namespace {
// 6E2750
BombProjectile* function_6E2750(s32 value, u32 arg1) {
    BombProjectile* bombProjectile = pointer<BombProjectile>(value - 996);
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 6E2760
BombProjectile* function_6E2760(BombProjectile* self, u32 arg1) {
    auto* bombProjectile = advance(self, -36);
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_6E2750), "auto_weapons", "function_6E2750", GAME_MEMBER(function_6E2750)},
    {EXE_ROW(fn::weapons::function_6E2760), "auto_weapons", "function_6E2760", GAME_MEMBER(function_6E2760)},
};
const bool installed = install(rows);
}  // namespace
}
