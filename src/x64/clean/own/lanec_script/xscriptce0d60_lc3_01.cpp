// xscriptce0d60_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptce0d60_lc3_calls.h"

namespace game::xscriptce0d60_lc3 {
namespace {
// CE0D60
void Static_DestroyLuaRegion() {
    as<String>(&g_108FF24)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_Static_DestroyLuaRegion), "lanec_script", "Static_DestroyLuaRegion", GAME_STDCALL(Static_DestroyLuaRegion)},
};
const bool installed = install(rows);
}  // namespace
}
