// xrenderce0ca0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0ca0_lc3_calls.h"

namespace game::xrenderce0ca0_lc3 {
namespace {
// CE0CA0
s32 D3D9Texture2DPool_StaticDestroy() {
    return exe::D3D9Texture2DPool_Destroy(game::exe::var::render::textures);
}

// CE0CB0
s32 Static_DestroyCubeTexturePool() {
    return exe::CubeTexturePool_Destroy(game::exe::var::render::cubes);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_D3D9Texture2DPool_StaticDestroy), "lanec_render", "D3D9Texture2DPool_StaticDestroy", GAME_STDCALL(D3D9Texture2DPool_StaticDestroy)},
    {EXE_ROW(fn::render::BSP_Static_DestroyCubeTexturePool), "lanec_render", "Static_DestroyCubeTexturePool", GAME_STDCALL(Static_DestroyCubeTexturePool)},
};
const bool installed = install(rows);
}  // namespace
}
