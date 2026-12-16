// xships963cb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships963cb0e_calls.h"

namespace game::xships963cb0e {
namespace {
// 963CB0
VehicleClass* VehicleClass_ConstructCargo(VehicleClass* self) {
    exe::ShipClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 963CF0
s32 function_963CF0() {
    return kText_MCargo;
}

// 963D30
VehicleClass* VehicleClass_ConstructBattleShip(VehicleClass* self) {
    exe::ShipClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass__;
    self->field_6C = kTable_VehicleClass___;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::VehicleClass_ConstructCargo), "auto_ships", "VehicleClass_ConstructCargo", GAME_MEMBER(VehicleClass_ConstructCargo)},
    {EXE_ROW(fn::ships::function_963CF0), "auto_ships", "function_963CF0", GAME_STDCALL(function_963CF0)},
    {EXE_ROW(fn::ships::VehicleClass_ConstructBattleShip), "auto_ships", "VehicleClass_ConstructBattleShip", GAME_MEMBER(VehicleClass_ConstructBattleShip)},
};
const bool installed = install(rows);
}  // namespace
}
