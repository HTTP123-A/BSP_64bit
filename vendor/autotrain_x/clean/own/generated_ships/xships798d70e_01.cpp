// xships798d70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships798d70e_calls.h"

namespace game::xships798d70e {
namespace {
// 798D70
s32 function_798D70(Object_1* self) {
    if (self->field_508 != 0) {
        auto* object = &self->field_500;
        auto* child_4 = object->field_4->field_4.get();
        auto* child_8 = child_4->field_8.get();
        if (child_8) {
            auto* child_E4 = child_8->field_E4.get();
            if (child_E4) return callVirtual<s32>(child_E4, 8);
        }
    }
    return 0;
}

x32::Rep rows[] = {
    {0x798D70, "auto_ships", "function_798D70", GAME_MEMBER(function_798D70)},
};
const bool installed = install(rows);
}  // namespace
}
