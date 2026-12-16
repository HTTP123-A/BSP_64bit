// xscript8897f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8897f0e_calls.h"

namespace game::xscript8897f0e {
namespace {
// 8897F0
void LIBINST_copy_two_words(LIBINST* self, Object_2* object) {
    if (self) {
        self->field_0 = object->field_0;
        self->field_4 = object->field_4;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LIBINST_copy_two_words), "auto_script", "LIBINST_copy_two_words", GAME_REGISTERS(LIBINST_copy_two_words)},
};
const bool installed = install(rows);
}  // namespace
}
