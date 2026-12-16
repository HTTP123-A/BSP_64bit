// xrendercd7b80_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7b80_lc3_calls.h"

namespace game::xrendercd7b80_lc3 {
namespace {
// CD7B80
s32 Static_InitializeCubeTexturePool() {
    exe::CubeTexturePool_Initialize(game::exe::var::render::cubes);
    return exe::function_BF6FF5(kFunction_Static_DestroyCubeTexturePool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::Static_InitializeCubeTexturePool), "lanec_render", "Static_InitializeCubeTexturePool", GAME_STDCALL(Static_InitializeCubeTexturePool)},
};
const bool installed = install(rows);
}  // namespace
}
