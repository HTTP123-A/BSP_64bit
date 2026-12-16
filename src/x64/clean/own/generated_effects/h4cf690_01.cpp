// by hand: fix_network, 15.12.2026; the judge: proven
#include "h4cf690_calls.h"

namespace game::h4cf690 {
namespace {
// 4CF690
void function_4CF690() {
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
    {EXE_ROW(fn::effects::function_4CF690), "auto_effects", "function_4CF690", GAME_STDCALL(function_4CF690)},
};
const bool installed = install(rows);
}  // namespace
}
