// xsharedce1050_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce1050_lc4_calls.h"

namespace game::xsharedce1050_lc4 {
namespace {
// CE1050
void function_CE1050() {
    as<String>(&g_109CEF4)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE1050), "lanec_shared", "function_CE1050", GAME_STDCALL(function_CE1050)},
};
const bool installed = install(rows);
}  // namespace
}
