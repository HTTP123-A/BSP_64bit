// by hand: fix_network, 15.12.2026; the judge: proven
#include "h4fa960_calls.h"

namespace game::h4fa960 {
namespace {
// 4FA960
// the record at the place field_4, which is kept as a number with a point
s32 function_4FA960(Object_1* self) { return s32(u32(s64(self->field_4)) * 108u) + self->field_14; }

x32::Rep rows[] = {
    {0x4FA960, "auto_menu", "function_4FA960", GAME_MEMBER(function_4FA960)},
};
const bool installed = install(rows);
}  // namespace
}
