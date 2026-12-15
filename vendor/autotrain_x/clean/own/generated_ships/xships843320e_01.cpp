// xships843320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships843320e_calls.h"

namespace game::xships843320e {
namespace {
// 843320
s32 function_843320(Object_1* self, s32 arg1) {
    const s32 value_794 = self->field_794;
    const s32 value = (arg1 - self->field_794) / 76;
    return value;
}

x32::Rep rows[] = {
    {0x843320, "auto_ships", "function_843320", GAME_MEMBER(function_843320)},
};
const bool installed = install(rows);
}  // namespace
}
