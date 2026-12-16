// xships74bc20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships74bc20e_calls.h"

namespace game::xships74bc20e {
namespace {
// 74BC20
UnitVehicleBase* function_74BC20(LandingShip* self, u32 arg1) {
    auto* unitVehicleBase = as<UnitVehicleBase>(advance(self, -36));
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
    {EXE_ROW(fn::ships::function_74BC20), "auto_ships", "function_74BC20", GAME_MEMBER(function_74BC20)},
};
const bool installed = install(rows);
}  // namespace
}
