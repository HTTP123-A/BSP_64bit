// xphysicscc8950_lc3_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysicscc8950_lc3_types.h"

namespace game::xphysicscc8950_lc3 {
constexpr u32 kFunction_DynConvexShapePool_StaticDestroy = game::exe::fn::other::BSP_DynConvexShapePool_StaticDestroy;
constexpr u32 kFunction_DynGeneralConvexIntersect_StaticTeardown = game::exe::fn::other::BSP_DynGeneralConvexIntersect_StaticTeardown;
namespace exe {
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 DynGeneralConvexIntersect_ConstructGlobal() { return callVia<s32>(k3_00C48FD0, game::exe::fn::other::BSP_DynGeneralConvexIntersect_ConstructGlobal, 0); }
inline s32 Mit_PoolAllocator_532_128_Construct() { return callVia<s32>(k3_00407C70, game::exe::fn::other::Mit_PoolAllocator_532_128_Construct_00407C70, 0); }
}
}
