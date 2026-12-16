// xships82b890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships82b890e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82b890e {
namespace {
// 82B890
void function_82B890() {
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

// 82B900
void function_82B900() {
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
    {EXE_ROW(fn::ships::fn_82B890), "auto_ships", "function_82B890", GAME_STDCALL(function_82B890)},
    {EXE_ROW(fn::ships::fn_82B900), "auto_ships", "function_82B900", GAME_STDCALL(function_82B900)},
};
extern "C" const x32::Fn k3a_0082B890 = GAME_STDCALL(function_82B890); extern "C" void k3_0082B890(x32::Cpu& c) { k3a_0082B890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B900 = GAME_STDCALL(function_82B900); extern "C" void k3_0082B900(x32::Cpu& c) { k3a_0082B900(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
