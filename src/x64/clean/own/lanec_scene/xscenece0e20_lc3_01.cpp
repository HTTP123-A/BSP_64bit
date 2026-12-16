// xscenece0e20_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenece0e20_lc3_calls.h"

namespace game::xscenece0e20_lc3 {
namespace {
// CE0E20
s32 Static_DestroyNodePool() {
    return exe::NativeNodePool_Destroy(game::exe::var::scene::nodePool);
}

// CE0E30
void CameraPool_DestroyStatic() {
    exe::CameraPool_Destruct(game::exe::var::poolGiveTo::pool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Static_DestroyNodePool), "lanec_scene", "Static_DestroyNodePool", GAME_STDCALL(Static_DestroyNodePool)},
    {EXE_ROW(fn::camera::BSP_CameraPool_DestroyStatic), "lanec_scene", "CameraPool_DestroyStatic", GAME_STDCALL(CameraPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
