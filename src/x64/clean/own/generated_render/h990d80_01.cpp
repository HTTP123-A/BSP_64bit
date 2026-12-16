// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h990d80_calls.h"

namespace game::h990d80 {
namespace {
// 990D80
u8* std_ctype_char_do_tolower_range(StdCtypeChar* self, u8* to, u8* to2) {
    void* p = &self->field_8;
    for (; to != to2; ++to) *to = exe::function_BF576A(*to, p);
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::std_ctype_char_do_tolower_range), "auto_render", "std_ctype_char_do_tolower_range", GAME_MEMBER(std_ctype_char_do_tolower_range)},
};
const bool installed = install(rows);
}  // namespace
}
