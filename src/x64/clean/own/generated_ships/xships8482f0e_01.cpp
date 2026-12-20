// xships8482f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships8482f0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships8482f0e {
namespace {
// 8482F0
s32 function_8482F0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_847FE0(arg1, arg2, arg3);
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    return arg3 - value2 * 28;
}

// 848380
Unit* Shipyard_Allocate(VehicleClass* self, s32 arg1) {
    auto* new_ = exe::operator_new(1956);
    std::memset(new_, 0, 1956u);
    Unit* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::Shipyard_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 8484A0
Object_4* function_8484A0(Object_4* self, Object_5* object) {
    u32 value_4 = object->field_4;
    if (value_4 != 0u) {
        const s32 value = object->field_8 - s32(value_4);
        const u32 value2 = value / 28;
        value_4 = value2;
    }
    if (exe::STL_Vector_Buy(self, value_4)) {
        const s32 value_8 = object->field_8;
        checked::checkIteratorRange(object->field_4, value_8);
        const u32 value_42 = object->field_4;
        checked::checkIteratorRange(value_42, object->field_8);
        const s32 value3 = value_42 & 0xFFFFFF00u;
        self->field_8 = exe::function_847340(value_42, value_8, self->field_4, self, value3, value3);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_8482F0), "auto_ships", "function_8482F0", GAME_CDECL(function_8482F0)},
    {EXE_ROW(fn::ships::Shipyard_Allocate), "auto_ships", "Shipyard_Allocate", GAME_MEMBER(Shipyard_Allocate)},
    {EXE_ROW(fn::ships::fn_8484A0), "auto_ships", "function_8484A0", GAME_MEMBER(function_8484A0)},
};
extern "C" const x32::Fn k3a_008482F0 = GAME_CDECL(function_8482F0); extern "C" void k3_008482F0(x32::Cpu& c) { k3a_008482F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008484A0 = GAME_MEMBER(function_8484A0); extern "C" void k3_008484A0(x32::Cpu& c) { k3a_008484A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
