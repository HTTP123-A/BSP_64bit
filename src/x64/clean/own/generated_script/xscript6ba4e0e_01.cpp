// xscript6ba4e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6ba4e0e_calls.h"

namespace game::xscript6ba4e0e {
namespace {
// 6BA4E0
void function_6BA4E0(Object_1* self) {
    self->field_2C = 6;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_6BA4E0), "auto_script", "function_6BA4E0", GAME_MEMBER(function_6BA4E0)},
};
const bool installed = install(rows);
}  // namespace
}
