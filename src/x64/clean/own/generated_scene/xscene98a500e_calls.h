// xscene98a500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene98a500e_types.h"

namespace game::xscene98a500e {

namespace exe {
inline s32 SpatialNode_DetachFromParent(Word self, Word a1) { return callVia<s32>(k3_0098A2C0, game::exe::fn::other::BSP_SpatialNode_DetachFromParent, self, {a1}); }
inline s32 SpatialIndex_RegisterNodeCells(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0098A310, game::exe::fn::other::BSP_SpatialIndex_RegisterNodeCells, self, edx_, {a1, a2}); }
inline s32 SpatialIndex_UnregisterNodeCells(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098A3D0, game::exe::fn::other::BSP_SpatialIndex_UnregisterNodeCells, self, edx_); }
inline s32 SpatialIndex_RemoveLooseNode(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098A4C0, game::exe::fn::other::BSP_SpatialIndex_RemoveLooseNode, self, edx_); }
inline s32 SpatialNode_RebuildWorldBounds(Word self) { return callVia<s32>(k3_0098A750, game::exe::fn::other::BSP_SpatialNode_RebuildWorldBounds, self); }
inline s32 SpatialNode_SetLocalBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A920, game::exe::fn::physics::setLocalBox, self, {a1, a2}); }
inline s32 SpatialIndex_CellOfPoint(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098AD60, game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, self, edx_); }
inline s32 SpatialNode_MergeChildBounds(Word self, Word a1) { return callVia<s32>(k3_0098B530, game::exe::fn::other::BSP_SpatialNode_MergeChildBounds, self, {a1}); }
inline s32 SpatialNode_AttachAsChild(Word self, Word a1) { return callVia<s32>(k3_0098B920, game::exe::fn::other::BSP_SpatialNode_AttachAsChild, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline Ref<SpatialNode>* operator_new(Word a1) { return call<Ref<SpatialNode>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_BF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(game::exe::fn::other::fn_BF59B4, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 HitRecord_SetEntity(Word self, Word a1) { return callVia<s32>(k3_00470370, game::exe::fn::other::BSP_HitRecord_SetEntity, self, {a1}); }
inline s32 Vector3f_MinMax(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00722B20, game::exe::fn::other::BSP_Vector3f_MinMax, self, edx_, {a1, a2}); }
inline bool Geometry_SegmentBoxHit(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<bool>(k3_0085CDB0, game::exe::fn::other::BSP_Geometry_SegmentBoxHit, self, edx_, {a1, a2, a3}); }
}
}
