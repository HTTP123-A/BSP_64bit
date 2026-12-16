// xscript5f9470e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript5f9470e_calls.h"

namespace game::xscript5f9470e {
namespace {
// 5F9470
void function_5F9470(Object_1* self, s32 value) {
    self->field_8C = u8(value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_5F9470), "auto_script", "function_5F9470", GAME_MEMBER(function_5F9470)},
};
const bool installed = install(rows);
}  // namespace
}
