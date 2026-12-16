// xships963e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships963e00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships963e00e {
namespace {
// 963E00
s32 SubmarineClass_GetClassName() {
    return kText_MSubmarine;
}

// 963EC0
VehicleClass* VehicleClass_ConstructMotherShip(VehicleClass* self) {
    exe::ShipClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SubmarineClass_GetClassName), "auto_ships", "SubmarineClass_GetClassName", GAME_STDCALL(SubmarineClass_GetClassName)},
    {EXE_ROW(fn::ships::BSP_VehicleClass_ConstructMotherShip), "auto_ships", "VehicleClass_ConstructMotherShip", GAME_MEMBER(VehicleClass_ConstructMotherShip)},
};
extern "C" const x32::Fn k3a_00963EC0 = GAME_MEMBER(VehicleClass_ConstructMotherShip); extern "C" void k3_00963EC0(x32::Cpu& c) { k3a_00963EC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
