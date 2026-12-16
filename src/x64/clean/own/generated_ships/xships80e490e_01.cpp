// xships80e490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships80e490e_calls.h"

namespace game::xships80e490e {
namespace {
// 80E490
s32 UnitInstance_GetPartsObject(UnitInstance* self) {
    return self->field_1018;
}

// 810010
s32 ship_motion_word_4f8(BSP* self) {
    return self->field_4F8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unitInstance::getPartsObject), "auto_ships", "UnitInstance_GetPartsObject", GAME_MEMBER(UnitInstance_GetPartsObject)},
    {EXE_ROW(fn::ships::ship_motion_word_4f8), "auto_ships", "ship_motion_word_4f8", GAME_MEMBER(ship_motion_word_4f8)},
};
const bool installed = install(rows);
}  // namespace
}
