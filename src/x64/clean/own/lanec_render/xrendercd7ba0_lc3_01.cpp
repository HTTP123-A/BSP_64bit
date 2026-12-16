// xrendercd7ba0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7ba0_lc3_calls.h"

namespace game::xrendercd7ba0_lc3 {
namespace {
// CD7BA0
s32 Static_InitializeVolumeTexturePool() {
    exe::D3D9SurfacePool_Construct(game::exe::var::render::volumes);
    return exe::function_BF6FF5(kFunction_Static_DestroyVolumeTexturePool);
}

// CD7BC0
s32 MaterialPassPool_StaticInitialize() {
    exe::MaterialPassPool_Construct(game::exe::var::render::passes);
    return exe::function_BF6FF5(kFunction_MaterialPassPool_StaticShutdown);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::Static_InitializeVolumeTexturePool), "lanec_render", "Static_InitializeVolumeTexturePool", GAME_STDCALL(Static_InitializeVolumeTexturePool)},
    {EXE_ROW(fn::render::MaterialPassPool_StaticInitialize), "lanec_render", "MaterialPassPool_StaticInitialize", GAME_STDCALL(MaterialPassPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
