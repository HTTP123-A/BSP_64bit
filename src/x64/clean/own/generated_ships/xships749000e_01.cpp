// xships749000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships749000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships749000e {
namespace {
// 749000
s32 MLandFort_GetTypeName() {
    return kText_MLandFort;
}

// 749180
VehicleClass* VehicleClass_ConstructLandFort(VehicleClass* self) {
    exe::VehicleClass_ConstructBase(self);
    self->vtable = kTable_VehicleClassCFF790;
    self->field_6C = kTable_VehicleClassCFF790_;
    self->length = 0;
    self->field_144 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_154 = 0;
    self->field_158 = 0;
    self->field_15C = 0;
    self->field_160 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::MLandFort_GetTypeName), "auto_ships", "MLandFort_GetTypeName", GAME_STDCALL(MLandFort_GetTypeName)},
    {EXE_ROW(fn::other::BSP_VehicleClass_ConstructLandFort), "auto_ships", "VehicleClass_ConstructLandFort", GAME_MEMBER(VehicleClass_ConstructLandFort)},
};
extern "C" const x32::Fn k3a_00749180 = GAME_MEMBER(VehicleClass_ConstructLandFort); extern "C" void k3_00749180(x32::Cpu& c) { k3a_00749180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
