// xships723170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships723170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::BSP_PartShape_CopyLocalBounds), "auto_ships", "PartShape_CopyLocalBounds", GAME_MEMBER(PartShape_CopyLocalBounds)},
};
extern "C" const x32::Fn k3a_00723170 = GAME_MEMBER(PartShape_CopyLocalBounds); extern "C" void k3_00723170(x32::Cpu& c) { k3a_00723170(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
