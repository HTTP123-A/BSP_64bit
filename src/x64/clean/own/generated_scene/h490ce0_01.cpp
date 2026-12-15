// by hand: fix_network, 15.12.2026; the judge: proven
#include "h490ce0_calls.h"

namespace game::h490ce0 {
namespace {
// 490CE0
void function_490CE0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_bool_too_long, 21);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, 0xd83f98);
    return;
}

x32::Rep rows[] = {
    {0x490CE0, "auto_scene", "function_490CE0", GAME_STDCALL(function_490CE0)},
};
const bool installed = install(rows);
}  // namespace
}
