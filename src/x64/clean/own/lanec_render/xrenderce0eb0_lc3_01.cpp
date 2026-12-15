// xrenderce0eb0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0eb0_lc3_calls.h"

namespace game::xrenderce0eb0_lc3 {
namespace {
// CE0EB0
s32 DirectionalLightPool_AtExitDestroy() {
    return exe::DirectionalLightPool_Destroy(0x1090154u);
}

// CE0EC0
s32 DrawSectionPool_DestroyStatic() {
    return exe::DrawSectionPool_Destroy(0x10901D4u);
}

x32::Rep rows[] = {
    {0xCE0EB0, "lanec_render", "DirectionalLightPool_AtExitDestroy", GAME_STDCALL(DirectionalLightPool_AtExitDestroy)},
    {0xCE0EC0, "lanec_render", "DrawSectionPool_DestroyStatic", GAME_STDCALL(DrawSectionPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
