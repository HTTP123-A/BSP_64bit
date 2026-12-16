// xscript750430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript750430e_calls.h"

namespace game::xscript750430e {
namespace {
// 750430
void LineOfSightTrigger_DestructBody(LineOfSightTrigger* self) {
    auto* callbackOwner = !self ? nullptr : &self->field_30;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::LuaTrigger_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LineOfSightTrigger_DestructBody), "auto_script", "LineOfSightTrigger_DestructBody", GAME_MEMBER(LineOfSightTrigger_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
