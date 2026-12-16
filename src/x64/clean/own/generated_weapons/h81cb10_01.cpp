// by hand: fix_network, 15.12.2026; the judge: proven
#include "h81cb10_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h81cb10 {
namespace {
// 81CB10
void function_81CB10() {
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
    {EXE_ROW(fn::weapons::fn_81CB10), "auto_weapons", "function_81CB10", GAME_STDCALL(function_81CB10)},
};
extern "C" const x32::Fn k3a_0081CB10 = GAME_STDCALL(function_81CB10); extern "C" void k3_0081CB10(x32::Cpu& c) { k3a_0081CB10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
