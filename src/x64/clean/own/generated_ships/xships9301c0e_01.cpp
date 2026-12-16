// xships9301c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9301c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships9301c0e {
namespace {
// 9301C0
void function_9301C0() {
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

// 9302A0
void function_9302A0() {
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
    {EXE_ROW(fn::ships::fn_9301C0), "auto_ships", "function_9301C0", GAME_STDCALL(function_9301C0)},
    {EXE_ROW(fn::ships::fn_9302A0), "auto_ships", "function_9302A0", GAME_STDCALL(function_9302A0)},
};
extern "C" const x32::Fn k3a_009301C0 = GAME_STDCALL(function_9301C0); extern "C" void k3_009301C0(x32::Cpu& c) { k3a_009301C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009302A0 = GAME_STDCALL(function_9302A0); extern "C" void k3_009302A0(x32::Cpu& c) { k3a_009302A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
