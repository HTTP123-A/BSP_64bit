// xships82af10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82af10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82af10e {
namespace {
// 82AF10
s32 function_82AF10(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_82A2E0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 64 + arg1;
}

// 82B220
Object_2* function_82B220(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_82A1B0(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 82B7B0
void function_82B7B0() {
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
    {EXE_ROW(fn::ships::fn_82AF10), "auto_ships", "function_82AF10", GAME_MEMBER(function_82AF10)},
    {EXE_ROW(fn::ships::fn_82B220), "auto_ships", "function_82B220", GAME_MEMBER(function_82B220)},
    {EXE_ROW(fn::ships::fn_82B7B0), "auto_ships", "function_82B7B0", GAME_STDCALL(function_82B7B0)},
};
extern "C" const x32::Fn k3a_0082AF10 = GAME_MEMBER(function_82AF10); extern "C" void k3_0082AF10(x32::Cpu& c) { k3a_0082AF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B220 = GAME_MEMBER(function_82B220); extern "C" void k3_0082B220(x32::Cpu& c) { k3a_0082B220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B7B0 = GAME_STDCALL(function_82B7B0); extern "C" void k3_0082B7B0(x32::Cpu& c) { k3a_0082B7B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
