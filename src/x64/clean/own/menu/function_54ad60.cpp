// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_54ad60_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_function_54ad60 {
namespace {
// 54AD60
void function_54AD60() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, game::exe::var::text::vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = game::exe::var::rdata::rdata_D69260;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_54AD60), "menu_function_54ad60", "function_54AD60", GAME_STDCALL(function_54AD60)},
};
extern "C" const x32::Fn k3a_0054AD60 = GAME_STDCALL(function_54AD60); extern "C" void k3_0054AD60(x32::Cpu& c) { k3a_0054AD60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
