// xshareda616d0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda616d0_lc3_calls.h"

namespace game::xshareda616d0_lc3 {
namespace {
// A616D0
s32 function_A616D0(s32 value) {
    const float x = float(std::cos(double(exe::luaL_checknumber(value, 1))));
    exe::function_A679D0(value, lowWord(x), highWord(x));
    return 1;
}

// A618D0
s32 function_A618D0(s32 value) {
    const float checknumber = exe::luaL_checknumber(value, 1);
    const float x = std::fmod(checknumber, exe::luaL_checknumber(value, 2));
    exe::function_A679D0(value, lowWord(x), highWord(x));
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A616D0), "lanec_shared", "function_A616D0", GAME_MEMBER(function_A616D0)},
    {EXE_ROW(fn::shared::function_A618D0), "lanec_shared", "function_A618D0", GAME_MEMBER(function_A618D0)},
};
const bool installed = install(rows);
}  // namespace
}
