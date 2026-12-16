// xships758390e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships758390e_calls.h"

namespace game::xships758390e {
namespace {
// 758390
void ShipInstance_OnHealthChangedThunk(ShipInstance* self) {
    exe::ShipInstance_OnHealthChanged(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipInstance_OnHealthChangedThunk), "auto_ships", "ShipInstance_OnHealthChangedThunk", GAME_MEMBER(ShipInstance_OnHealthChangedThunk)},
};
const bool installed = install(rows);
}  // namespace
}
