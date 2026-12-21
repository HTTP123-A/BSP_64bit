// xships42dc20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/view_bridge.h"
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
    const auto& source = ::camera_input::mode(object);
    auto& pose = ::camera_input::mode(self);
    pose.offset = source.offset;
    const auto flag = std::bit_cast<u32>(source.slide) & 255u;
    pose.slide = std::bit_cast<float>((std::bit_cast<u32>(pose.slide) & ~255u) | flag);
    pose.distance = source.distance;
    matrix->field_138 = object2->field_138;
    matrix->field_134 = object2->field_134;
    matrix->field_D0 = object2->field_D0;
    pose.aim = source.aim;
    ::camera_input::publish(self);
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

extern "C" const x32::Fn k3a_0042DC20 = GAME_MEMBER(ShipCamera_CopyState); extern "C" void k3_0042DC20(x32::Cpu& c) { k3a_0042DC20(c); }   // K3 direct target
x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipCamera_CopyState), "auto_ships", "ShipCamera_CopyState", k3a_0042DC20},
    {EXE_ROW(fn::ships::ShipCamera_FocusEntity), "auto_ships", "ShipCamera_FocusEntity", GAME_MEMBER(ShipCamera_FocusEntity)},
    {EXE_ROW(fn::ships::ShipCaptainCamera_CopyStateFromCamera), "auto_ships", "ShipCaptainCamera_CopyStateFromCamera", GAME_MEMBER(ShipCaptainCamera_CopyStateFromCamera)},
};
const bool installed = install(rows);
}  // namespace
}
