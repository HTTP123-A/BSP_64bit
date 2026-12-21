// xshareda61b70_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshareda61b70_lc3_calls.h"

namespace game::xshareda61b70_lc3 {
namespace {
// A64520
s32 function_A64520(s32 value) {
    auto* checkudata = exe::luaL_checkudata(value, 1, kText_FILE);
    const s32 checkudata2 = *checkudata;
    if (checkudata2 != 0 && checkudata2 != exe::function_BFE3F8() && checkudata2 != exe::function_BFE3F8() + 32 && checkudata2 != exe::function_BFE3F8() + 64) {
        exe::aux_close(value);
    }
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_A64520), "lanec_shared", "function_A64520", GAME_MEMBER(function_A64520)},
};
const bool installed = install(rows);
}  // namespace
}
