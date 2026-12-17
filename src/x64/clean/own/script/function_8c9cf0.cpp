// by hand: fix_network, 15.12.2026; the judge: proven
#include "function_8c9cf0_calls.h"

namespace game::script_function_8c9cf0 {
namespace {
// 8C9CF0
void function_8C9CF0() {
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
    {EXE_ROW(fn::script::function_8C9CF0), "script_function_8c9cf0", "function_8C9CF0", GAME_STDCALL(function_8C9CF0)},
};
const bool installed = install(rows);
}  // namespace
}
