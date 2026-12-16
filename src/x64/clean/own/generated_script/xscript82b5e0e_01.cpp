// xscript82b5e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript82b5e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript82b5e0e {
namespace {
// 82B5E0
void function_82B5E0(Object_1* self, s32 extra, s32* to, u32, u32, u32) {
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

// 82B9E0
void function_82B9E0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_82B5E0), "auto_script", "function_82B5E0", GAME_REGISTERS(function_82B5E0)},
    {EXE_ROW(fn::script::fn_82B9E0), "auto_script", "function_82B9E0", GAME_STDCALL(function_82B9E0)},
};
extern "C" const x32::Fn k3a_0082B9E0 = GAME_STDCALL(function_82B9E0); extern "C" void k3_0082B9E0(x32::Cpu& c) { k3a_0082B9E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
