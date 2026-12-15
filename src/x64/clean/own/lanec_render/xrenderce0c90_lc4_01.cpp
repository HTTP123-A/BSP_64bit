// xrenderce0c90_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderce0c90_lc4_calls.h"

namespace game::xrenderce0c90_lc4 {
namespace {
// CE0C90
s32 D3D9SurfacePool_StaticDestroy() {
    return exe::D3D9SurfacePool_Destroy(0x108DB00u);
}

// CE0D90
void function_CE0D90() {
    const s32 global_108FF44 = g_108FF44;
    if (global_108FF44 != 0) exe::free(global_108FF44);
    g_108FF44 = 0;
    g_108FF48 = 0;
    g_108FF4C = 0;
}

x32::Rep rows[] = {
    {0xCE0C90, "lanec_render", "D3D9SurfacePool_StaticDestroy", GAME_STDCALL(D3D9SurfacePool_StaticDestroy)},
    {0xCE0D90, "lanec_render", "function_CE0D90", GAME_STDCALL(function_CE0D90)},
};
const bool installed = install(rows);
}  // namespace
}
