// xweapons4181a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons4181a0e_calls.h"

namespace game::xweapons4181a0e {
namespace {
// 4181A0
s32 function_4181A0(Object_1* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    return self->field_4 + arg1 * 12;
}

x32::Rep rows[] = {
    {0x4181A0, "auto_weapons", "function_4181A0", GAME_MEMBER(function_4181A0)},
};
const bool installed = install(rows);
}  // namespace
}
