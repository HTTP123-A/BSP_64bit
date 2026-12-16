// xships80e3d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships80e3d0e_calls.h"

namespace game::xships80e3d0e {
namespace {
// 80E3D0
u8 function_80E3D0(Object_1* self) {
    return self->field_1174;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_80E3D0), "auto_ships", "function_80E3D0", GAME_MEMBER(function_80E3D0)},
};
const bool installed = install(rows);
}  // namespace
}
