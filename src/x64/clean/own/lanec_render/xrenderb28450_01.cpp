// xrenderb28450_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb28450_calls.h"

namespace game::xrenderb28450 {
namespace {
// B28450
void function_B28450() {

}

// B28460
void function_B28460() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::function_B28450), "lanec_render", "function_B28450", GAME_STDCALL(function_B28450)},
    {EXE_ROW(fn::render::function_B28460), "lanec_render", "function_B28460", GAME_STDCALL(function_B28460)},
};
const bool installed = install(rows);
}  // namespace
}
