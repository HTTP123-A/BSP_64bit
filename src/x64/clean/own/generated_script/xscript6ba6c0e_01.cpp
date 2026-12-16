// xscript6ba6c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6ba6c0e_calls.h"

namespace game::xscript6ba6c0e {
namespace {
// 6BA6C0
s32 function_6BA6C0(Object_1* self) {
    return self->field_58;
}

// 6BA6D0
void function_6BA6D0(Object_2* self, s32 limit) {
    self->field_58 = limit;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_6BA6C0), "auto_script", "function_6BA6C0", GAME_MEMBER(function_6BA6C0)},
    {EXE_ROW(fn::script::function_6BA6D0), "auto_script", "function_6BA6D0", GAME_MEMBER(function_6BA6D0)},
};
const bool installed = install(rows);
}  // namespace
}
