// xships6dfd10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6dfd10e_calls.h"

namespace game::xships6dfd10e {
namespace {
// 6DFD10
void* ShipUnit_VSlot30_Sub72C(Battleship* self) {
    if (!self) return nullptr;
    return &self->field_72C;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipUnit_VSlot30_Sub72C), "auto_ships", "ShipUnit_VSlot30_Sub72C", GAME_MEMBER(ShipUnit_VSlot30_Sub72C)},
};
const bool installed = install(rows);
}  // namespace
}
