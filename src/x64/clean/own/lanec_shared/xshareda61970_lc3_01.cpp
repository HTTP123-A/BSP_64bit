// xshareda61970_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda61970_lc3_calls.h"

namespace game::xshareda61970_lc3 {
namespace {
// A61970
s32 function_A61970(s32 value) {
    const float x = std::sqrt(exe::luaL_checknumber(value, 1));
    exe::function_A679D0(value, lowWord(x), highWord(x));
    return 1;
}

// A619A0 math.pow: lua64.cpp (math_pow_exe), with the exe's pow
x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A61970), "lanec_shared", "function_A61970", GAME_MEMBER(function_A61970)},
};
const bool installed = install(rows);
}  // namespace
}
