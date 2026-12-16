// xrendercd7b40_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7b40_lc4_calls.h"

namespace game::xrendercd7b40_lc4 {
namespace {
// CD7B40
s32 D3D9SurfacePool_StaticInitialize() {
    exe::D3D9SurfacePool_Construct(game::exe::var::render::surfaces);
    return exe::function_BF6FF5(kFunction_D3D9SurfacePool_StaticDestroy);
}

// CD7CF0
s32 function_CD7CF0() {
    return exe::function_BF6FF5(kFunction_CE0DD0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9SurfacePool_StaticInitialize), "lanec_render", "D3D9SurfacePool_StaticInitialize", GAME_STDCALL(D3D9SurfacePool_StaticInitialize)},
    {EXE_ROW(fn::render::function_CD7CF0), "lanec_render", "function_CD7CF0", GAME_STDCALL(function_CD7CF0)},
};
const bool installed = install(rows);
}  // namespace
}
