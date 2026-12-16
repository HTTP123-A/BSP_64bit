// xweapons4353a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons4353a0e_calls.h"

namespace game::xweapons4353a0e {
namespace {
// 4353A0
void BombViewCamera_Destruct(BombViewCamera* self, s32 extra) {
    exe::TargetObserver_Destruct(&self->field_384);
    exe::CameraMover_DestructBase(self, extra);
}

// ---- functions whose arguments come in registers
void enter_4353A0(Cpu& c) { enterPrivate(c, 0, [&] { return BombViewCamera_Destruct(incoming<BombViewCamera*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::weapons::BSP_BombViewCamera_Destruct), "auto_weapons", "BombViewCamera_Destruct", enter_4353A0},
};
const bool installed = install(rows);
}  // namespace
}
