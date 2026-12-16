// xshareda61640_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda61640_lc3_calls.h"

namespace game::xshareda61640_lc3 {
namespace {
// A61640
s32 function_A61640(s32 value) {
    const float x = std::fabs(exe::luaL_checknumber(value, 1));
    exe::function_A679D0(value, lowWord(x), highWord(x));
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A61640), "lanec_shared", "function_A61640", GAME_MEMBER(function_A61640)},
};
const bool installed = install(rows);
}  // namespace
}
