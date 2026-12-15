// xships4d1ce0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4d1ce0e_calls.h"

namespace game::xships4d1ce0e {
namespace {
// 4D1CE0
void function_4D1CE0(s32 value, s32 arg1, s32 arg2) {
    exe::STL_StringRange_Destroy_1C(arg1, arg2, value, arg2);
}

// 4D3A70
void function_4D3A70(Object_1* self) {
    const s32 value_8 = self->field_8;
    const s32 value_4 = self->field_4;
    u32 local[2]{};
    exe::function_4D17C0(self, local, self, value_4, self, value_8);
}

x32::Rep rows[] = {
    {0x4D1CE0, "auto_ships", "function_4D1CE0", GAME_MEMBER(function_4D1CE0)},
    {0x4D3A70, "auto_ships", "function_4D3A70", GAME_MEMBER(function_4D3A70)},
};
const bool installed = install(rows);
}  // namespace
}
