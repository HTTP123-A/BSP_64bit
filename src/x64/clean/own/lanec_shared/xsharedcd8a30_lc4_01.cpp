// xsharedcd8a30_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8a30_lc4_calls.h"

namespace game::xsharedcd8a30_lc4 {
namespace {
// CD8A30
s32 function_CD8A30() {
    exe::function_BF7CD1(game::exe::var::data::data_1090AF0, 2504, 20, kFunction_RandomState_ConstructDefault, kFunction_TaggedLeaf_NoOp);
    return exe::function_BF6FF5(kFunction_CE1020);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8A30), "lanec_shared", "function_CD8A30", GAME_STDCALL(function_CD8A30)},
};
const bool installed = install(rows);
}  // namespace
}
