// xrendercd8060_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd8060_lc3_calls.h"

namespace game::xrendercd8060_lc3 {
namespace {
// CD8060
s32 PointLightPool_InitializeStatic() {
    exe::PointLightPool_Initialize(game::exe::var::render::pointLights);
    return exe::function_BF6FF5(kFunction_PointLightPool_DestroyStatic);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::PointLightPool_InitializeStatic), "lanec_render", "PointLightPool_InitializeStatic", GAME_STDCALL(PointLightPool_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
