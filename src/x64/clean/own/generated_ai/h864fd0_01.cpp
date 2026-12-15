// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h864fd0_calls.h"

namespace game::h864fd0 {
namespace {
// 864FD0
u8 function_864FD0(Object_1* self, s32 arg1) {
    return exe::UnitGunneryVisibility_Test(self->unitGunneryVisibility_68, arg1);
}

x32::Rep rows[] = {
    {0x864FD0, "auto_ai", "function_864FD0", GAME_MEMBER(function_864FD0)},
};
const bool installed = install(rows);
}  // namespace
}
