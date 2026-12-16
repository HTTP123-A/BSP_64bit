// xweapons6ea400e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6ea400e_calls.h"

namespace game::xweapons6ea400e {
namespace {
// 6EA400
void DepthChargeClass_Destruct(DepthChargeClass* self) {
    auto* child_E8 = self->field_E8.get();
    if (child_E8) {
        letGo(child_E8);
        self->field_E8.address = 0;
    }
    exe::BombClass_DestructBody(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::DepthChargeClass_Destruct), "auto_weapons", "DepthChargeClass_Destruct", GAME_MEMBER(DepthChargeClass_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
