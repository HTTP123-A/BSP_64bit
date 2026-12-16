// xrenderce0cc0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0cc0_lc3_calls.h"

namespace game::xrenderce0cc0_lc3 {
namespace {
// CE0CC0
s32 Static_DestroyVolumeTexturePool() {
    return exe::D3D9SurfacePool_Destroy(game::exe::var::render::volumes);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_Static_DestroyVolumeTexturePool), "lanec_render", "Static_DestroyVolumeTexturePool", GAME_STDCALL(Static_DestroyVolumeTexturePool)},
};
const bool installed = install(rows);
}  // namespace
}
