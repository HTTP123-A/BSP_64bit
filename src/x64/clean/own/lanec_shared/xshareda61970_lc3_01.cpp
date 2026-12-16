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

// A619A0
s32 function_A619A0(s32 value) {
    exe::luaL_checknumber(value, 1);
    const float checknumber = exe::luaL_checknumber(value, 2);
    exe::CRT_PowDispatchCurrentControls();
    exe::function_A679D0(value, lowWord(checknumber), highWord(checknumber));
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A61970), "lanec_shared", "function_A61970", GAME_MEMBER(function_A61970)},
    {EXE_ROW(fn::shared::function_A619A0), "lanec_shared", "function_A619A0", GAME_MEMBER(function_A619A0)},
};
const bool installed = install(rows);
}  // namespace
}
