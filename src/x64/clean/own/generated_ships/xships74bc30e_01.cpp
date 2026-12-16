// xships74bc30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74bc30e_calls.h"

namespace game::xships74bc30e {
namespace {
// 74BC30
UnitVehicleBase* function_74BC30(LandingShip* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -1836));
    const s32 value_1198 = unitVehicleBase->field_1198;
    if (value_1198 != 0) exe::free(value_1198);
    unitVehicleBase->field_1198 = 0;
    unitVehicleBase->field_119C = 0;
    unitVehicleBase->field_11A0 = 0;
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

// 74BC40
UnitVehicleBase* function_74BC40(LandingShip* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -784));
    const s32 value_1198 = unitVehicleBase->field_1198;
    if (value_1198 != 0) exe::free(value_1198);
    unitVehicleBase->field_1198 = 0;
    unitVehicleBase->field_119C = 0;
    unitVehicleBase->field_11A0 = 0;
    exe::UnitVehicleBase_Destruct(unitVehicleBase);
    if (arg1 & 1) exe::free_BF6989(unitVehicleBase);
    return unitVehicleBase;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_74BC30), "auto_ships", "function_74BC30", GAME_MEMBER(function_74BC30)},
    {EXE_ROW(fn::ships::function_74BC40), "auto_ships", "function_74BC40", GAME_MEMBER(function_74BC40)},
};
const bool installed = install(rows);
}  // namespace
}
