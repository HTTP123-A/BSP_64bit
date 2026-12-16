// xsharedcd7ff0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7ff0_lc4_calls.h"

namespace game::xsharedcd7ff0_lc4 {
namespace {
// CD7FF0
void function_CD7FF0() {
    exe::TypeInfo_InitializeCameraAnimator(game::exe::var::data::data_10900EC);
}

// CD8000
void function_CD8000() {
    exe::Optimized3dNodeAnimator_InitializeTypeInfo(game::exe::var::hotDraw::skinnedAnimator);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7FF0), "lanec_shared", "function_CD7FF0", GAME_STDCALL(function_CD7FF0)},
    {EXE_ROW(fn::shared::function_CD8000), "lanec_shared", "function_CD8000", GAME_STDCALL(function_CD8000)},
};
const bool installed = install(rows);
}  // namespace
}
