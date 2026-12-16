// xrenderce0eb0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0eb0_lc3_calls.h"

namespace game::xrenderce0eb0_lc3 {
namespace {
// CE0EB0
s32 DirectionalLightPool_AtExitDestroy() {
    return exe::DirectionalLightPool_Destroy(game::exe::var::render::directLights);
}

// CE0EC0
s32 DrawSectionPool_DestroyStatic() {
    return exe::DrawSectionPool_Destroy(game::exe::var::render::sections);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DirectionalLightPool_AtExitDestroy), "lanec_render", "DirectionalLightPool_AtExitDestroy", GAME_STDCALL(DirectionalLightPool_AtExitDestroy)},
    {EXE_ROW(fn::render::BSP_DrawSectionPool_DestroyStatic), "lanec_render", "DrawSectionPool_DestroyStatic", GAME_STDCALL(DrawSectionPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
