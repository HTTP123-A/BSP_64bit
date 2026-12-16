// xships963db0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships963db0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships963db0e {
namespace {
// 963DB0
VehicleClass* VehicleClass_ConstructSubmarine(VehicleClass* self) {
    exe::ShipClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    self->field_80C = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_VehicleClass_ConstructSubmarine), "auto_ships", "VehicleClass_ConstructSubmarine", GAME_MEMBER(VehicleClass_ConstructSubmarine)},
};
extern "C" const x32::Fn k3a_00963DB0 = GAME_MEMBER(VehicleClass_ConstructSubmarine); extern "C" void k3_00963DB0(x32::Cpu& c) { k3a_00963DB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
