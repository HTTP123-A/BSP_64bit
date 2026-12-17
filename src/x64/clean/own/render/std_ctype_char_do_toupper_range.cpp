// by hand: fix_scene, 15.12.2026; the judge: proven
#include "std_ctype_char_do_toupper_range_calls.h"

namespace game::render_std_ctype_char_do_toupper_range {
namespace {
// 990DD0
u8* std_ctype_char_do_toupper_range(StdCtypeChar* self, u8* to, u8* to2) {
    void* p = &self->field_8;
    for (; to != to2; ++to) *to = exe::function_BF5F87(*to, p);
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::std_ctype_char_do_toupper_range), "render_std_ctype_char_do_toupper_range", "std_ctype_char_do_toupper_range", GAME_MEMBER(std_ctype_char_do_toupper_range)},
};
const bool installed = install(rows);
}  // namespace
}
