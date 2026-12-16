// xweapons6ea4c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6ea4c0e_calls.h"

namespace game::xweapons6ea4c0e {
namespace {
// 6EA4C0
FlakBulletClass* function_6EA4C0(FlakBulletClass* self, u32 arg1) {
    self->field_0 = kTable_FlakBulletClass;
    exe::BulletClass_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6EA570
void TorpedoClass_Destruct(TorpedoClass* self) {
    auto* child_D8 = self->field_D8.get();
    if (child_D8) {
        letGo(child_D8);
        self->field_D8.address = 0;
    }
    exe::BombClass_DestructBody(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::function_6EA4C0), "auto_weapons", "function_6EA4C0", GAME_MEMBER(function_6EA4C0)},
    {EXE_ROW(fn::weapons::TorpedoClass_Destruct), "auto_weapons", "TorpedoClass_Destruct", GAME_MEMBER(TorpedoClass_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
