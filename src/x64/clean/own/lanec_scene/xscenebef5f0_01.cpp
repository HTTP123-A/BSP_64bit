// xscenebef5f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebef5f0_calls.h"

namespace game::xscenebef5f0 {
namespace {
// BEF5F0
void function_BEF5F0(u32, u32, u32) {

}

// BEFAF0
void function_BEFAF0() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_BEF5F0), "lanec_scene", "function_BEF5F0", GAME_STDCALL(function_BEF5F0)},
    {EXE_ROW(fn::scene::function_BEFAF0), "lanec_scene", "function_BEFAF0", GAME_STDCALL(function_BEFAF0)},
};
const bool installed = install(rows);
}  // namespace
}
