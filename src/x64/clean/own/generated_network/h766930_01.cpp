// by hand: fix_network, 15.12.2026; the judge: proven
#include "h766930_calls.h"

namespace game::h766930 {
namespace {
// 766930
void function_766930() {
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
    {EXE_ROW(fn::network::function_766930), "auto_network", "function_766930", GAME_STDCALL(function_766930)},
};
const bool installed = install(rows);
}  // namespace
}
