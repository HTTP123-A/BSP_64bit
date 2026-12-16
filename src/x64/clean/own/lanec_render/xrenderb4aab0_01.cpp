// xrenderb4aab0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb4aab0_calls.h"

namespace game::xrenderb4aab0 {
namespace {
// B4AAB0
void function_B4AAB0() {

}

// B4B480
void PhysicalIndexBuffer_NoOpSlot10() {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::function_B4AAB0), "lanec_render", "function_B4AAB0", GAME_STDCALL(function_B4AAB0)},
    {EXE_ROW(fn::render::PhysicalIndexBuffer_NoOpSlot10), "lanec_render", "PhysicalIndexBuffer_NoOpSlot10", GAME_STDCALL(PhysicalIndexBuffer_NoOpSlot10)},
};
const bool installed = install(rows);
}  // namespace
}
