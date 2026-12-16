// xscene98a500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene98a500e_types.h"

namespace game::xscene98a500e {

namespace exe {
inline s32 SpatialNode_DetachFromParent(Word self, Word a1) { return callVia<s32>(k3_0098A2C0, 0x98A2C0, self, {a1}); }
inline s32 SpatialIndex_RegisterNodeCells(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0098A310, 0x98A310, self, edx_, {a1, a2}); }
inline s32 SpatialIndex_UnregisterNodeCells(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098A3D0, 0x98A3D0, self, edx_); }
inline s32 SpatialIndex_RemoveLooseNode(Word self, Word edx_) { return callRegistersVia<s32>(k3_0098A4C0, 0x98A4C0, self, edx_); }
inline s32 SpatialNode_RebuildWorldBounds(Word self) { return call<s32>(0x98A750, self); }
inline s32 SpatialNode_SetLocalBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_0098A920, 0x98A920, self, {a1, a2}); }
inline s32 SpatialIndex_CellOfPoint(Word self, Word edx_) { return callRegisters<s32>(0x98AD60, self, edx_); }
inline s32 SpatialNode_MergeChildBounds(Word self, Word a1) { return callVia<s32>(k3_0098B530, 0x98B530, self, {a1}); }
inline s32 SpatialNode_AttachAsChild(Word self, Word a1) { return callVia<s32>(k3_0098B920, 0x98B920, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline Ref<SpatialNode>* operator_new(Word a1) { return call<Ref<SpatialNode>*>(0xBF55BE, 0, {a1}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(0xBF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(0xBF59B4, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 HitRecord_SetEntity(Word self, Word a1) { return callVia<s32>(k3_00470370, 0x470370, self, {a1}); }
inline s32 Vector3f_MinMax(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x722B20, self, edx_, {a1, a2}); }
inline bool Geometry_SegmentBoxHit(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<bool>(0x85CDB0, self, edx_, {a1, a2, a3}); }
}
}
