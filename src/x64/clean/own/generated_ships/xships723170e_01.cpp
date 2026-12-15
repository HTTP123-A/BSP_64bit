// xships723170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships723170e_calls.h"

namespace game::xships723170e {
namespace {
// 723170
void PartShape_CopyLocalBounds(PartShape* self, Vec3* minimum, Vec3* maximum) {
    minimum->x = self->field_38;
    minimum->y = self->field_3C;
    minimum->z = self->field_40;
    maximum->x = self->field_44;
    maximum->y = self->field_48;
    maximum->z = self->field_4C;
}

x32::Rep rows[] = {
    {0x723170, "auto_ships", "PartShape_CopyLocalBounds", GAME_MEMBER(PartShape_CopyLocalBounds)},
};
const bool installed = install(rows);
}  // namespace
}
