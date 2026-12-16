// xscene721ed0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene721ed0_types.h"

namespace game::xscene721ed0 {
constexpr u32 kTable_GeomMeshElement = 0xCFDBC8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_vtable_CFB978 = 0xCFB978;   // table of functions
constexpr u32 kText_r = 0xCFDBFC;   // "`{r"
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline DebugDraw* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<DebugDraw*>(0x4142E0, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 STL_VectorU16_CopyConstruct(Word self, Word a1) { return call<s32>(0x58AAC0, self, {a1}); }
inline s32 function_637640(Word self) { return call<s32>(0x637640, self); }
inline s32 STL_Vector_Size6(Word self) { return call<s32>(0x721ED0, self); }
inline s32 function_7227E0(Word self) { return call<s32>(0x7227E0, self); }
inline s32 function_722840(Word self) { return callVia<s32>(k3_00722840, 0x722840, self); }
inline s32 STL_UninitCopy6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7237C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Fill6(Word a1, Word a2, Word a3) { return call<s32>(0x724890, 0, {a1, a2, a3}); }
inline s32 GeomMesh_DebugDrawWireframe(Word self, Word a1, Word a2) { return call<s32>(0x724A20, self, {a1, a2}); }
inline s32 function_725260(Word a1, Word a2, Word a3) { return call<s32>(0x725260, 0, {a1, a2, a3}); }
inline s32 STL_DestroyRange_GeomMeshElement(Word a1, Word a2) { return call<s32>(0x725670, 0, {a1, a2}); }
inline s32 function_725730(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00725730, 0x725730, self, {a1, a2, a3}); }
inline s32 GeomMeshElement_Destruct(Word self) { return call<s32>(0x725830, self); }
inline s32 function_725A10(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x725A10, self, {a1, a2, a3}); }
inline s32 function_725C50() { return callVia<s32>(k3_00725C50, 0x725C50, 0); }
inline s32 function_725CC0() { return callVia<s32>(k3_00725CC0, 0x725CC0, 0); }
inline s32 STL_Vector_Assign_Words(Word self, Word a1) { return call<s32>(0x726180, self, {a1}); }
inline s32 STL_Copy_GeomMeshElements(Word a1, Word a2, Word a3) { return call<s32>(0x726760, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward_GeomMeshElements(Word a1, Word a2, Word a3) { return call<s32>(0x726830, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_GeomMeshElements(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x726A80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_726C20(Word a1, Word a2, Word a3) { return call<s32>(0x726C20, 0, {a1, a2, a3}); }
inline s32 function_726C80(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00726C80, 0x726C80, self, {a1, a2, a3}); }
inline s32 function_726D50(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x726D50, self, {a1, a2, a3}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return call<s32>(0x728860, 0, {a1, a2, a3}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
