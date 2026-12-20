// xshareda616d0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda616d0_lc3_calls.h"
#include "lua_math.h"

namespace game::xshareda616d0_lc3 {
namespace {
// A616D0
s32 function_A616D0(s32 value) {
    return lua_math::push(value, lua_math::viaCrt(game::exe::fn::libcrt::cos, {lua_math::check(value, 1)}));
}

// A618D0
s32 function_A618D0(s32 value) {
    const double number = lua_math::check(value, 1);
    const double by = lua_math::check(value, 2);
    return lua_math::push(value, lua_math::viaCrt(game::exe::fn::libcrt::fmod, {number, by}));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A616D0), "lanec_shared", "function_A616D0", GAME_MEMBER(function_A616D0)},
    {EXE_ROW(fn::shared::function_A618D0), "lanec_shared", "function_A618D0", GAME_MEMBER(function_A618D0)},
};
const bool installed = install(rows);
}  // namespace
}
