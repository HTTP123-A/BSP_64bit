// xships42eb90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships42eb90e_calls.h"

namespace game::xships42eb90e {
namespace {
// 42EB90
void SubmarineCamera_AdoptFrom(SubmarineCamera* self, Object_2* result) {
    self->field_404 = 1;
    if (result) {
        if (!callVirtual<bool>(result, 23, {79})) {
            if (!callVirtual<bool>(result, 23, {84})) return;
            result = exe::function_798D70(result);
            if (!result || !callVirtual<bool>(result, 23, {79})) return;
        }
        exe::SubmarineCamera_CopyStateIfSameTarget(self, result);
    }
}

// 42F5C0
void ShipCamera_Reset(ShipCamera* self) {
    exe::Entity_InheritRaceAndActivate(self);
    if (self->field_3E8 == 0) {
        self->field_3A4 = 1e+02f;
        self->field_3A8 = 0.0f;
        self->field_3A0 = 0;
        exe::Matrix_Copy4x4X87(&self->field_2B8, &self->field_74);
    }
    auto* observer_14 = self->field_3B0.observer_14.get();
    auto* object = &self->field_3B0;
    if (observer_14) {
        exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = 0;
    }
    self->field_3D4 = 0.0f;
    self->field_3D8 = 0;
    self->field_3E4 = 0.0f;
    self->field_3E0 = 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::SubmarineCamera_AdoptFrom), "auto_ships", "SubmarineCamera_AdoptFrom", GAME_MEMBER(SubmarineCamera_AdoptFrom)},
    {EXE_ROW(fn::ships::ShipCamera_Reset), "auto_ships", "ShipCamera_Reset", GAME_MEMBER(ShipCamera_Reset)},
};
const bool installed = install(rows);
}  // namespace
}
