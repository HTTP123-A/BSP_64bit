// xships963380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships963380e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships963380e {
namespace {
// 963380
ShipClass* ShipClass_ConstructBase(ShipClass* self) {
    exe::VehicleClass_ConstructBase(self);
    self->table = kTable_ShipClass;
    self->rotorParticle = kTable_ShipClass_;
    exe::function_BF7CD1(&self->field_138, 48, 20, kFunction_95B920, kFunction_9560F0);
    self->field_51C = 0;
    self->field_52C = 0;
    self->field_530 = 0;
    self->field_534 = 0;
    self->field_55C = 0;
    self->field_588 = 0;
    self->field_58C = 0;
    self->field_590 = 0;
    self->field_5AC = 0;
    self->field_630 = 0;
    self->field_634 = 0;
    self->field_650 = 0;
    self->field_654 = 0;
    self->field_658 = 0;
    self->field_65C = 0;
    self->field_668 = 0;
    self->field_66C = 0;
    self->field_670 = 0;
    self->field_674 = 0;
    self->field_678 = 0;
    self->field_67C = 0;
    self->field_680 = 0;
    self->field_684 = 0;
    self->field_688 = 0;
    self->field_68C = 0;
    self->field_690 = 0;
    self->field_694 = 0;
    self->field_698 = 0;
    self->field_6A4 = 0;
    self->field_6A8 = 0;
    self->field_6AC = 0;
    self->field_6B0 = 0;
    self->field_6C0 = 0;
    self->field_6C4 = 0;
    self->field_6C8 = 0;
    self->field_6D0 = 0;
    self->field_6D4 = 0;
    self->field_6D8 = 0;
    self->field_6E0 = 0;
    self->field_6E4 = 0;
    self->field_6E8 = 0;
    self->field_6F0 = 0;
    self->field_6F4 = 0;
    self->field_6F8 = 0;
    self->field_700 = 0;
    self->field_704 = 0;
    self->field_708 = 0;
    self->field_710 = 0;
    self->field_714 = 0;
    self->field_718 = 0;
    self->field_7A8 = 0;
    self->field_7AC = 0;
    self->field_7B0 = 0;
    self->field_7B8 = 0;
    self->field_7BC = 0;
    self->field_7C0 = 0;
    self->field_7C8 = 0;
    self->field_7CC = 0;
    self->field_7D0 = 0;
    self->field_7D8 = 0;
    self->field_7DC = 0;
    self->field_7E0 = 0;
    self->field_7E8 = 0;
    self->field_7EC = 0;
    self->field_7F0 = 0;
    self->field_7F8 = 0;
    self->field_7FC = 0;
    self->field_800 = 0;
    self->field_724 = 0;
    self->field_56C = 0;
    self->field_568 = 0;
    self->field_564 = 0;
    self->field_560 = 0;
    self->field_570 = 0;
    self->field_798 = 0.0f;
    self->field_79C = 0.0f;
    return self;
}

// 9635D0
float ShipClass_GetUnderwaterArmour(ShipClass* self) {
    return self->field_6B4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shipClass::construct), "auto_ships", "ShipClass_ConstructBase", GAME_MEMBER(ShipClass_ConstructBase)},
    {EXE_ROW(fn::ships::ShipClass_GetUnderwaterArmour), "auto_ships", "ShipClass_GetUnderwaterArmour", GAME_MEMBER(ShipClass_GetUnderwaterArmour)},
};
extern "C" const x32::Fn k3a_00963380 = GAME_MEMBER(ShipClass_ConstructBase); extern "C" void k3_00963380(x32::Cpu& c) { k3a_00963380(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
