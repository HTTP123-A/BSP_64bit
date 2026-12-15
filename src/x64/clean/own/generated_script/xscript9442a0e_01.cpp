// xscript9442a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript9442a0e_calls.h"

namespace game::xscript9442a0e {
namespace {
// 9442A0
void function_9442A0(Object_1* self) {
    auto* child_4 = self->field_4.get();
    for (;;) {
        auto* child_8 = self->field_8.get();
        if (child_4 == child_8) return;
        auto* child_C = child_4->field_C.get();
        if (child_C) {
            callVirtual(child_C, 0, {1});
            child_4->field_C.address = 0;
        }
        child_4 = advance(child_4, 16);
    }
}

x32::Rep rows[] = {
    {0x9442A0, "auto_script", "function_9442A0", GAME_MEMBER(function_9442A0)},
};
const bool installed = install(rows);
}  // namespace
}
