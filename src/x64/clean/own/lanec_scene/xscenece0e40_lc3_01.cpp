// xscenece0e40_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenece0e40_lc3_calls.h"

namespace game::xscenece0e40_lc3 {
namespace {
// CE0E40
s32 MeshObjectPool_DestroyStatic() {
    return exe::MeshObjectPool_Destroy(0x108FFF8u);
}

// CE0E50
s32 NativeModelPool_StaticDestroy() {
    return exe::NativeModelPool_Destroy(0x1090054u);
}

x32::Rep rows[] = {
    {0xCE0E40, "lanec_scene", "MeshObjectPool_DestroyStatic", GAME_STDCALL(MeshObjectPool_DestroyStatic)},
    {0xCE0E50, "lanec_scene", "NativeModelPool_StaticDestroy", GAME_STDCALL(NativeModelPool_StaticDestroy)},
};
const bool installed = install(rows);
}  // namespace
}
