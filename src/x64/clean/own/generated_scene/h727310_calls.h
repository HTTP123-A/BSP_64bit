#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h727310_types.h"

namespace game::h727310 {
constexpr u32 kTable_GeomMeshElement = game::exe::var::rdata::collisionElementVtable;   // table of functions
namespace exe {
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, game::exe::fn::scene::fileReadFloat, self); }
inline s32 StructuredNode_ReadU32Discarded(Word self) { return callVia<s32>(k3_00BE99E0, game::exe::fn::other::BSP_StructuredNode_ReadU32Discarded, self); }
inline s32 StructuredNode_ReadU32(Word self) { return callVia<s32>(k3_00BE9A00, game::exe::fn::scene::fileReadNumber, self); }
inline StructuredNode* StructuredNode_ReadU32ToOutParam(Word self, Word a1) { return callVia<StructuredNode*>(k3_00BE9A80, game::exe::fn::physics::readNumber, self, {a1}); }
inline u32 StructuredNode_GetControlWord(Word self) { return callVia<u32>(k3_00BE9B20, game::exe::fn::other::BSP_StructuredNode_GetControlWord, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, game::exe::fn::scene::fileSkip, self); }
inline s32 StructuredNodeHandle_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BEA010, game::exe::fn::scene::fileReadText, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return callVia<s32>(k3_004215D0, game::exe::fn::effect::appendMuzzle, self, {a1}); }
inline s32 MeshCategory_FromName(Word self) { return callVia<s32>(k3_007149D0, game::exe::fn::models::BSP_MeshCategory_FromName, self); }
inline s32 GeomMesh_BuildBoundsAndTrees(Word self) { return callVia<s32>(k3_00725380, game::exe::fn::models::BSP_GeomMesh_BuildBoundsAndTrees, self); }
inline s32 STL_VectorU16_Reserve(Word self, Word a1) { return callVia<s32>(k3_00725AA0, game::exe::fn::other::STL_VectorU16_Reserve_00725aa0, self, {a1}); }
inline s32 function_725B40(Word self, Word a1) { return callVia<s32>(k3_00725B40, game::exe::fn::scene::fn_725B40, self, {a1}); }
inline s32 STL_Vector_Assign_Words(Word self, Word a1) { return callVia<s32>(k3_00726180, game::exe::fn::other::STL_Vector_Assign_Words_00726180, self, {a1}); }
inline s32 function_7262A0(Word self, Word a1) { return callVia<s32>(k3_007262A0, game::exe::fn::scene::fn_7262A0, self, {a1}); }
inline s32 STL_CheckedWordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007263B0, game::exe::fn::other::STL_CheckedWordVector_InsertOne, self, {a1, a2, a3, a4}); }
inline s32 function_726670(Word self, Word a1) { return callVia<s32>(k3_00726670, game::exe::fn::scene::fn_726670, self, {a1}); }
inline s32 GeomMeshElementVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00726D80, game::exe::fn::models::BSP_GeomMeshElementVector_Reserve, self, {a1}); }
inline s32 GeomMeshElementVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_00727260, game::exe::fn::models::BSP_GeomMeshElementVector_PushBack, self, {a1}); }
}
}
