// xphysicscc8950_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicscc8950_lc3_calls.h"

namespace game::xphysicscc8950_lc3 {
namespace {
// CC8950
s32 DynGeneralConvexIntersect_StaticInitialize() {
    exe::DynGeneralConvexIntersect_ConstructGlobal();
    return exe::function_BF6FF5(kFunction_DynGeneralConvexIntersect_StaticTeardown);
}

// CC89C0
s32 DynConvexShapePool_StaticInitialize() {
    exe::Mit_PoolAllocator_532_128_Construct();
    return exe::function_BF6FF5(kFunction_DynConvexShapePool_StaticDestroy);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::physics::DynGeneralConvexIntersect_StaticInitialize), "lanec_physics", "DynGeneralConvexIntersect_StaticInitialize", GAME_STDCALL(DynGeneralConvexIntersect_StaticInitialize)},
    {EXE_ROW(fn::physics::DynConvexShapePool_StaticInitialize), "lanec_physics", "DynConvexShapePool_StaticInitialize", GAME_STDCALL(DynConvexShapePool_StaticInitialize)},
};
const bool installed = install(rows);
}  // namespace
}
