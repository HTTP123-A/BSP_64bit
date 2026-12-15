// by hand: fix_network, 15.12.2026; the judge: proven
#include "h7d7a80_calls.h"

namespace game::h7d7a80 {
namespace {
// 7D7A80
u8 function_7D7A80(Object_1* self) {
    return self->field_94;
}

x32::Rep rows[] = {
    {0x7D7A80, "auto_mixed", "function_7D7A80", GAME_MEMBER(function_7D7A80)},
};
const bool installed = install(rows);
}  // namespace
}
