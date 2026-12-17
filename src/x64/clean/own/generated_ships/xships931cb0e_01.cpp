// xships931cb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships931cb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships931cb0e {
namespace {
// 931CB0
Object_2* uninit_swap_move_vectors(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
    Object_3 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::function_930CE0(object2, &local);
        const s32 value_4 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_4;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    const s32 value_42 = local.field_4;
    if (value_42 != 0) exe::free(value_42);
    return object2;
}

// 9320D0
s32 function_9320D0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::uninit_fill_n_vectors(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 9321C0
void function_9321C0(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_931D90(arg1, arg2, arg3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::uninit_swap_move_vectors_00931cb0), "auto_ships", "uninit_swap_move_vectors", GAME_REGISTERS(uninit_swap_move_vectors)},
    {EXE_ROW(fn::ships::fn_9320D0), "auto_ships", "function_9320D0", GAME_MEMBER(function_9320D0)},
    {EXE_ROW(fn::ships::fn_9321C0), "auto_ships", "function_9321C0", GAME_CDECL(function_9321C0)},
};
extern "C" const x32::Fn k3a_00931CB0 = GAME_REGISTERS(uninit_swap_move_vectors); extern "C" void k3_00931CB0(x32::Cpu& c) { k3a_00931CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009320D0 = GAME_MEMBER(function_9320D0); extern "C" void k3_009320D0(x32::Cpu& c) { k3a_009320D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009321C0 = GAME_CDECL(function_9321C0); extern "C" void k3_009321C0(x32::Cpu& c) { k3a_009321C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
