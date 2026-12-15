// xscript6b7e70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b7e70e_calls.h"

namespace game::xscript6b7e70e {
namespace {
// 6B7E70
s32 LuaMachine_GetTop(LuaMachine* self) {
    auto* state = self->state.get();
    return state->field_8 - state->field_C >> 4;
}

x32::Rep rows[] = {
    {0x6B7E70, "auto_script", "LuaMachine_GetTop", GAME_MEMBER(LuaMachine_GetTop)},
};
const bool installed = install(rows);
}  // namespace
}
