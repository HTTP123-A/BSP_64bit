// xphysicscd9240_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicscd9240_lc3_calls.h"

namespace game::xphysicscd9240_lc3 {
namespace {
// CD9240
s32 DynConvexShapePool_StaticDestroy() {
    return exe::Mit_PoolAllocator_532_128_DestroyGlobal();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_DynConvexShapePool_StaticDestroy), "lanec_physics", "DynConvexShapePool_StaticDestroy", GAME_STDCALL(DynConvexShapePool_StaticDestroy)},
};
const bool installed = install(rows);
}  // namespace
}
