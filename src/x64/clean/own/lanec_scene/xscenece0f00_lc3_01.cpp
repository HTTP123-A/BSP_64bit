// xscenece0f00_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenece0f00_lc3_calls.h"

namespace game::xscenece0f00_lc3 {
namespace {
// CE0F00
s32 GroupPool_DestroyStatic() {
    return exe::GroupPool_Destroy(0x10902F4u);
}

// CE0F20
void MatrixIndexedModelPool_DestroyStatic() {
    exe::Mit_PoolAllocator_400_32_Destruct(0x1090390u);
}

x32::Rep rows[] = {
    {0xCE0F00, "lanec_scene", "GroupPool_DestroyStatic", GAME_STDCALL(GroupPool_DestroyStatic)},
    {0xCE0F20, "lanec_scene", "MatrixIndexedModelPool_DestroyStatic", GAME_STDCALL(MatrixIndexedModelPool_DestroyStatic)},
};
const bool installed = install(rows);
}  // namespace
}
