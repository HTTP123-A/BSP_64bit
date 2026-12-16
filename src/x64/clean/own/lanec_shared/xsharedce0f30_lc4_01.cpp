// xsharedce0f30_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0f30_lc4_calls.h"

namespace game::xsharedce0f30_lc4 {
namespace {
// CE0F30
void function_CE0F30() {
    exe::Mit_PoolAllocator_404_32_Destruct(game::exe::var::scene::backValue4);
}

// CE0F40
void function_CE0F40() {
    g_E130A8 = kTable_ResourceInterface;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0F30), "lanec_shared", "function_CE0F30", GAME_STDCALL(function_CE0F30)},
    {EXE_ROW(fn::shared::fn_CE0F40), "lanec_shared", "function_CE0F40", GAME_STDCALL(function_CE0F40)},
};
const bool installed = install(rows);
}  // namespace
}
