// xships4c94e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships4c94e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships4c94e0e {
namespace {
// 4C94E0
Object_2* function_4C94E0(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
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

// 4CF590
void ReferencePointerRange_Release_Forward(ReferencePointerRange* self, ReferencePointerRange* referencePointerRange, s32 arg2) {
    exe::ReferencePointerRange_Release(referencePointerRange, arg2, self, arg2);
}

// 4CF5B0
void function_4CF5B0() {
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
    {EXE_ROW(fn::ships::fn_4C94E0), "auto_ships", "function_4C94E0", GAME_REGISTERS(function_4C94E0)},
    {EXE_ROW(fn::other::BSP_ReferencePointerRange_Release_Forward), "auto_ships", "ReferencePointerRange_Release_Forward", GAME_MEMBER(ReferencePointerRange_Release_Forward)},
    {EXE_ROW(fn::ships::fn_4CF5B0), "auto_ships", "function_4CF5B0", GAME_STDCALL(function_4CF5B0)},
};
extern "C" const x32::Fn k3a_004C94E0 = GAME_REGISTERS(function_4C94E0); extern "C" void k3_004C94E0(x32::Cpu& c) { k3a_004C94E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CF590 = GAME_MEMBER(ReferencePointerRange_Release_Forward); extern "C" void k3_004CF590(x32::Cpu& c) { k3a_004CF590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CF5B0 = GAME_STDCALL(function_4CF5B0); extern "C" void k3_004CF5B0(x32::Cpu& c) { k3a_004CF5B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
