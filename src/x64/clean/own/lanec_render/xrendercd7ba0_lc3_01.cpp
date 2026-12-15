// xrendercd7ba0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrendercd7ba0_lc3_calls.h"

namespace game::xrendercd7ba0_lc3 {
namespace {
// CD7BA0
s32 Static_InitializeVolumeTexturePool() {
    exe::D3D9SurfacePool_Construct(0x108DBA8u);
    return exe::function_BF6FF5(kFunction_Static_DestroyVolumeTexturePool);
}

// CD7BC0
s32 MaterialPassPool_StaticInitialize() {
    exe::MaterialPassPool_Construct(0x108FBF8u);
    return exe::function_BF6FF5(kFunction_MaterialPassPool_StaticShutdown);
}

x32::Rep rows[] = {
    {0xCD7BA0, "lanec_render", "Static_InitializeVolumeTexturePool", GAME_STDCALL(Static_InitializeVolumeTexturePool)},
    {0xCD7BC0, "lanec_render", "MaterialPassPool_StaticInitialize", GAME_STDCALL(MaterialPassPool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
