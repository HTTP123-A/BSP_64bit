// xsharedce0ef0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0ef0_lc4_calls.h"

namespace game::xsharedce0ef0_lc4 {
namespace {
// CE0EF0
void function_CE0EF0() {
    exe::Mit_PoolAllocator_480_32_Destruct(game::exe::var::data::data_10902A8);
}

// CE0F10
void function_CE0F10() {
    exe::Mit_PoolAllocator_404_32_Destruct(game::exe::var::scene::backValue3);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0EF0), "lanec_shared", "function_CE0EF0", GAME_STDCALL(function_CE0EF0)},
    {EXE_ROW(fn::shared::fn_CE0F10), "lanec_shared", "function_CE0F10", GAME_STDCALL(function_CE0F10)},
};
const bool installed = install(rows);
}  // namespace
}
