// xsharedbccda0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedbccda0_lc3_calls.h"

namespace game::xsharedbccda0_lc3 {
namespace {
// BCCDA0
s32 function_BCCDA0(s32 extra, s32 arg1) {
    return exe::malloc(extra * arg1);
}

// ---- functions whose arguments come in registers
void enter_BCCDA0(Cpu& c) { enterPrivate(c, 1, [&] { return function_BCCDA0(incoming<s32>(c.edx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_BCCDA0), "lanec_shared", "function_BCCDA0", enter_BCCDA0},
};
const bool installed = install(rows);
}  // namespace
}
