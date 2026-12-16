// xscenece0e40_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenece0e40_lc3_calls.h"

namespace game::xscenece0e40_lc3 {
namespace {
// CE0E40
s32 MeshObjectPool_DestroyStatic() {
    return exe::MeshObjectPool_Destroy(game::exe::var::scene::meshPool);
}

// CE0E50
s32 NativeModelPool_StaticDestroy() {
    return exe::NativeModelPool_Destroy(game::exe::var::scene::modelPool);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_MeshObjectPool_DestroyStatic), "lanec_scene", "MeshObjectPool_DestroyStatic", GAME_STDCALL(MeshObjectPool_DestroyStatic)},
    {EXE_ROW(fn::models::BSP_NativeModelPool_StaticDestroy), "lanec_scene", "NativeModelPool_StaticDestroy", GAME_STDCALL(NativeModelPool_StaticDestroy)},
};
const bool installed = install(rows);
}  // namespace
}
