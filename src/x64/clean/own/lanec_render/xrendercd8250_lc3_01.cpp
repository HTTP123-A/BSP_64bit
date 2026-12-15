// xrendercd8250_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd8250_lc3_calls.h"

namespace game::xrendercd8250_lc3 {
namespace {
// CD8250
s32 DrawSectionPool_InitializeStatic() {
    exe::DrawSectionPool_Construct(0x10901D4u);
    return exe::function_BF6FF5(kFunction_DrawSectionPool_DestroyStatic);
}

x32::Rep rows[] = {
    {0xCD8250, "lanec_render", "DrawSectionPool_InitializeStatic", GAME_STDCALL(DrawSectionPool_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
