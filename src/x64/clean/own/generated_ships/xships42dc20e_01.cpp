// xships42dc20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships42dc20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships42dc20e {
namespace {
// 42DC20
void ShipCamera_CopyState(ShipCamera* self, Object_3* object) {
    at<s32>(&self->field_2B8, 304) = 10;
    self->field_2B8.field_D4 = object->field_2B8.field_D4;
    auto* object2 = &object->field_2B8;
    self->field_2B8.field_CC = object2->field_CC;
    auto* matrix = &self->field_2B8;
    matrix->field_DC = object2->field_DC;
    matrix->field_E0 = object2->field_E0;
    matrix->field_D8 = object2->field_D8;
    matrix->field_F0 = object2->field_F0;
    matrix->field_E8 = object2->field_E8;
    matrix->field_EC = object2->field_EC;
    matrix->field_138 = object2->field_138;
    matrix->field_134 = object2->field_134;
    matrix->field_D0 = object2->field_D0;
    exe::Matrix_Copy4x4X87(matrix, object2);
}

// 42EA40
// to polish: 6 places without a name
void ShipCamera_FocusEntity(ShipCamera* self, Observer* observer, float x2, float x3, float x4, float x5) {
    auto* object = as<Object_6>(advance(&self->field_2B8, 248));
    at<u8>(&self->field_2B8, 288) = 1;
    auto* observer_14 = object->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, object);
    }
    at<float>(&self->field_2B8, 284) = x3;
    at<float>(&self->field_2B8, 292) = x2;
    at<float>(&self->field_2B8, 296) = x4;
    at<float>(&self->field_2B8, 300) = x5;
}

// 42EAC0
void ShipCaptainCamera_CopyStateFromCamera(ShipCaptainCamera* self, Object_8* result) {
    if (result) {
        if (!callVirtual<bool>(result, 23, {80})) {
            if (!callVirtual<bool>(result, 23, {84})) return;
            result = exe::function_798D70(result);
            if (!result || !callVirtual<bool>(result, 23, {80})) return;
        }
        exe::ShipCaptainCamera_CopyStateIfSameShip(self, result);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipCamera_CopyState), "auto_ships", "ShipCamera_CopyState", GAME_MEMBER(ShipCamera_CopyState)},
    {EXE_ROW(fn::ships::ShipCamera_FocusEntity), "auto_ships", "ShipCamera_FocusEntity", GAME_MEMBER(ShipCamera_FocusEntity)},
    {EXE_ROW(fn::ships::ShipCaptainCamera_CopyStateFromCamera), "auto_ships", "ShipCaptainCamera_CopyStateFromCamera", GAME_MEMBER(ShipCaptainCamera_CopyStateFromCamera)},
};
extern "C" const x32::Fn k3a_0042DC20 = GAME_MEMBER(ShipCamera_CopyState); extern "C" void k3_0042DC20(x32::Cpu& c) { k3a_0042DC20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
