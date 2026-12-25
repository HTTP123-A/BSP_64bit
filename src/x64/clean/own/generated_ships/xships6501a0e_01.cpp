// xships6501a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6501a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships6501a0e {
namespace {
// 650830
SubmarineCamera* SubmarineCamera_Construct(SubmarineCamera* self) {
    exe::ShipCamera_ConstructBase(self);
    self->pose = kTable_SubmarineCamera;
    self->field_10 = kTable_SubmarineCamera_;
    self->field_24 = kTable_SubmarineCamera__;
    self->field_170 = kTable_SubmarineCamera___;
    self->field_405 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_SubmarineCamera_Construct), "auto_ships", "SubmarineCamera_Construct", GAME_MEMBER(SubmarineCamera_Construct)},
};
extern "C" const x32::Fn k3a_00650830 = GAME_MEMBER(SubmarineCamera_Construct); extern "C" void k3_00650830(x32::Cpu& c) { k3a_00650830(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
