// xsharedce1010_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce1010_lc4_calls.h"

namespace game::xsharedce1010_lc4 {
namespace {
// CE1010
void function_CE1010() {

}

// CE1020
void function_CE1020() {
    exe::destroyArray(game::exe::var::data::data_1090AF0, 2504, 20, kFunction_TaggedLeaf_NoOp);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE1010), "lanec_shared", "function_CE1010", GAME_STDCALL(function_CE1010)},
    {EXE_ROW(fn::shared::fn_CE1020), "lanec_shared", "function_CE1020", GAME_STDCALL(function_CE1020)},
};
const bool installed = install(rows);
}  // namespace
}
