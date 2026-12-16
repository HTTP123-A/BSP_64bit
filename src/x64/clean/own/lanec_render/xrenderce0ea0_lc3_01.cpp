// xrenderce0ea0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0ea0_lc3_calls.h"

namespace game::xrenderce0ea0_lc3 {
namespace {
// CE0EA0
s32 PointLightPool_DestroyStatic() {
    return exe::PointLightPool_Destroy(game::exe::var::render::pointLights);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_PointLightPool_DestroyStatic), "lanec_render", "PointLightPool_DestroyStatic", GAME_STDCALL(PointLightPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
