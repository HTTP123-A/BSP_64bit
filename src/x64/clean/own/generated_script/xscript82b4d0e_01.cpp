// xscript82b4d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript82b4d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript82b4d0e {
namespace {
// 82B4D0
Object_2* function_82B4D0(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = 0;
            const s32 value_0 = self->field_0;
            if (value_0 != 0) {
                object2->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
        }
        object2 = advance(object2, 4);
        self = advance(self, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_82B4D0), "auto_script", "function_82B4D0", GAME_REGISTERS(function_82B4D0)},
};
extern "C" const x32::Fn k3a_0082B4D0 = GAME_REGISTERS(function_82B4D0); extern "C" void k3_0082B4D0(x32::Cpu& c) { k3a_0082B4D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
