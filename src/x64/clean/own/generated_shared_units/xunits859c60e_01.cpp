// xunits859c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits859c60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout859c60e {
namespace {
// 859C60
bool Unit_IsDamaged(Unit* self) {
    if (!(self->fullHealth > self->health)) return false;
    return true;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Unit_IsDamaged), "auto_shared_units", "Unit_IsDamaged", GAME_MEMBER(Unit_IsDamaged)},
};
extern "C" const x32::Fn k3a_00859C60 = GAME_MEMBER(Unit_IsDamaged); extern "C" void k3_00859C60(x32::Cpu& c) { k3a_00859C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
