// xscenebe7cb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe7cb0_calls.h"

namespace game::xscenebe7cb0 {
namespace {
// BEA7E0
void function_BEA7E0() {

}

// BEA7F0
void function_BEA7F0() {

}

// BEC140
void Win32Platform_Slot10_NoOp(u32, u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_BEA7E0), "lanec_scene", "function_BEA7E0", GAME_STDCALL(function_BEA7E0)},
    {EXE_ROW(fn::scene::function_BEA7F0), "lanec_scene", "function_BEA7F0", GAME_STDCALL(function_BEA7F0)},
    {EXE_ROW(fn::scene::Win32Platform_Slot10_NoOp), "lanec_scene", "Win32Platform_Slot10_NoOp", GAME_STDCALL(Win32Platform_Slot10_NoOp)},
};
const bool installed = install(rows);
}  // namespace
}
