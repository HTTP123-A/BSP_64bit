#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h727310_types.h"

namespace game::h727310 {
constexpr u32 kTable_GeomMeshElement = 0xCFDBC8;   // table of functions
namespace exe {
inline float StructuredNode_ReadFloat(Word self) { return callFloatVia(k3_00BE99D0, 0xBE99D0, self); }
inline s32 StructuredNode_ReadU32Discarded(Word self) { return call<s32>(0xBE99E0, self); }
inline s32 StructuredNode_ReadU32(Word self) { return call<s32>(0xBE9A00, self); }
inline StructuredNode* StructuredNode_ReadU32ToOutParam(Word self, Word a1) { return call<StructuredNode*>(0xBE9A80, self, {a1}); }
inline u32 StructuredNode_GetControlWord(Word self) { return callVia<u32>(k3_00BE9B20, 0xBE9B20, self); }
inline s32 StructuredNode_SkipAndDetach(Word self) { return callVia<s32>(k3_00BE9C40, 0xBE9C40, self); }
inline s32 StructuredNodeHandle_ReadString(Word self, Word a1) { return callVia<s32>(k3_00BEA010, 0xBEA010, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 MSVC_Vector12_PushBack(Word self, Word a1) { return call<s32>(0x4215D0, self, {a1}); }
inline s32 MeshCategory_FromName(Word self) { return call<s32>(0x7149D0, self); }
inline s32 GeomMesh_BuildBoundsAndTrees(Word self) { return call<s32>(0x725380, self); }
inline s32 STL_VectorU16_Reserve(Word self, Word a1) { return call<s32>(0x725AA0, self, {a1}); }
inline s32 function_725B40(Word self, Word a1) { return callVia<s32>(k3_00725B40, 0x725B40, self, {a1}); }
inline s32 STL_Vector_Assign_Words(Word self, Word a1) { return call<s32>(0x726180, self, {a1}); }
inline s32 function_7262A0(Word self, Word a1) { return callVia<s32>(k3_007262A0, 0x7262A0, self, {a1}); }
inline s32 STL_CheckedWordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x7263B0, self, {a1, a2, a3, a4}); }
inline s32 function_726670(Word self, Word a1) { return callVia<s32>(k3_00726670, 0x726670, self, {a1}); }
inline s32 GeomMeshElementVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00726D80, 0x726D80, self, {a1}); }
inline s32 GeomMeshElementVector_PushBack(Word self, Word a1) { return call<s32>(0x727260, self, {a1}); }
}
}
