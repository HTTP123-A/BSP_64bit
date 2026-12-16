// xsharedcd8f30_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8f30_lc4_calls.h"

namespace game::xsharedcd8f30_lc4 {
namespace {
// CD8F30
void function_CD8F30() {
    g_109DB48 = exe::PerfCounter_CalibrateTicksPerSecond();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8F30), "lanec_shared", "function_CD8F30", GAME_STDCALL(function_CD8F30)},
};
const bool installed = install(rows);
}  // namespace
}
