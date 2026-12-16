// xsharedce0f50_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0f50_lc4_calls.h"

namespace game::xsharedce0f50_lc4 {
namespace {
// CE0F50
void function_CE0F50() {
    g_E130AC = kTable_ResourceInterface;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0F50), "lanec_shared", "function_CE0F50", GAME_STDCALL(function_CE0F50)},
};
const bool installed = install(rows);
}  // namespace
}
