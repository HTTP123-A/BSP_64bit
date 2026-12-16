// xscript8f9b80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript8f9b80e_calls.h"

namespace game::xscript8f9b80e {
namespace {
// 8F9B80
void function_8F9B80(Object_1* self, s32 extra, s32* to, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = 0;
            const s32 to2 = *to;
            if (to2 != 0) {
                self->field_0 = to2;
                call(u32(global_CE221C), 0, {to2 + 4});
            }
        }
        --extra;
        self = advance(self, 4);
    }
}

// 8F9D30
void function_8F9D30(Object_2* self, s32 extra, s32* to, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = 0;
            const s32 to2 = *to;
            if (to2 != 0) {
                self->field_0 = to2;
                call(u32(global_CE221C), 0, {to2 + 4});
            }
        }
        --extra;
        self = advance(self, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_8F9B80), "auto_script", "function_8F9B80", GAME_REGISTERS(function_8F9B80)},
    {EXE_ROW(fn::script::function_8F9D30), "auto_script", "function_8F9D30", GAME_REGISTERS(function_8F9D30)},
};
const bool installed = install(rows);
}  // namespace
}
