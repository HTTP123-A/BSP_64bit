// xships93b1c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships93b1c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships93b1c0e {
namespace {
// 93B1C0
s32 function_93B1C0(s32 arg1, s32 arg2, s32 arg3) {
    exe::named_row_copy(arg1, arg2, arg3);
    return (arg2 - arg1 >> 4) * 16 + arg3;
}

// 93B210
// to polish: 2 places without a name
void named_row_uninit_fill_n(Object_1* self, s32 extra, Object_2* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            auto* string = as<String>(advance(self, 4));
            auto* string2 = as<String>(advance(object, 4));
            self->field_0 = object->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            self->field_C = object->field_C;
        }
        --extra;
        self = advance(self, 16);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_93B1C0), "auto_ships", "function_93B1C0", GAME_CDECL(function_93B1C0)},
    {EXE_ROW(fn::app::named_row_uninit_fill_n_0093b210), "auto_ships", "named_row_uninit_fill_n", GAME_REGISTERS(named_row_uninit_fill_n)},
};
extern "C" const x32::Fn k3a_0093B1C0 = GAME_CDECL(function_93B1C0); extern "C" void k3_0093B1C0(x32::Cpu& c) { k3a_0093B1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093B210 = GAME_REGISTERS(named_row_uninit_fill_n); extern "C" void k3_0093B210(x32::Cpu& c) { k3a_0093B210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
