// xships80e490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships80e490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
extern "C" const x32::Fn k3a_0080E490 = GAME_MEMBER(UnitInstance_GetPartsObject); extern "C" void k3_0080E490(x32::Cpu& c) { k3a_0080E490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
