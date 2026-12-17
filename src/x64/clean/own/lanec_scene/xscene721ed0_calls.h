// xscene721ed0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene721ed0_types.h"

namespace game::xscene721ed0 {
constexpr u32 kTable_GeomMeshElement = game::exe::var::rdata::collisionElementVtable;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_vtable_CFB978 = game::exe::var::rdata::rdata_CFB978;   // table of functions
constexpr u32 kText_r = game::exe::var::rdata::rdata_CFDBFC;   // "`{r"
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline DebugDraw* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<DebugDraw*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 STL_VectorU16_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0058AAC0, game::exe::fn::other::STL_VectorU16_CopyConstruct_0058aac0, self, {a1}); }
inline s32 function_637640(Word self) { return callVia<s32>(k3_00637640, game::exe::fn::other::fn_637640, self); }
inline s32 STL_Vector_Size6(Word self) { return callVia<s32>(k3_00721ED0, game::exe::fn::other::STL_Vector_Size6_00721ed0, self); }
inline s32 function_7227E0(Word self) { return callVia<s32>(k3_007227E0, game::exe::fn::scene::fn_7227E0, self); }
inline s32 function_722840(Word self) { return callVia<s32>(k3_00722840, game::exe::fn::scene::fn_722840, self); }
inline s32 STL_UninitCopy6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007237C0, game::exe::fn::app::STL_UninitCopy6_007237c0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Fill6(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00724890, game::exe::fn::other::STL_Fill6_00724890, 0, {a1, a2, a3}); }
inline s32 GeomMesh_DebugDrawWireframe(Word self, Word a1, Word a2) { return callVia<s32>(k3_00724A20, game::exe::fn::render::BSP_GeomMesh_DebugDrawWireframe, self, {a1, a2}); }
inline s32 function_725260(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00725260, game::exe::fn::other::fn_725260, 0, {a1, a2, a3}); }
inline s32 STL_DestroyRange_GeomMeshElement(Word a1, Word a2) { return callVia<s32>(k3_00725670, game::exe::fn::models::STL_DestroyRange_GeomMeshElement_00725670, 0, {a1, a2}); }
inline s32 function_725730(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00725730, game::exe::fn::scene::fn_725730, self, {a1, a2, a3}); }
inline s32 GeomMeshElement_Destruct(Word self) { return callVia<s32>(k3_00725830, game::exe::fn::models::BSP_GeomMeshElement_Destruct, self); }
inline s32 function_725A10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00725A10, game::exe::fn::other::fn_725A10, self, {a1, a2, a3}); }
inline s32 function_725C50() { return callVia<s32>(k3_00725C50, game::exe::fn::scene::fn_725C50, 0); }
inline s32 function_725CC0() { return callVia<s32>(k3_00725CC0, game::exe::fn::scene::fn_725CC0, 0); }
inline s32 STL_Vector_Assign_Words(Word self, Word a1) { return callVia<s32>(k3_00726180, game::exe::fn::other::STL_Vector_Assign_Words_00726180, self, {a1}); }
inline s32 STL_Copy_GeomMeshElements(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00726760, game::exe::fn::models::STL_Copy_GeomMeshElements_00726760, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward_GeomMeshElements(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00726830, game::exe::fn::models::STL_CopyBackward_GeomMeshElements_00726830, 0, {a1, a2, a3}); }
inline s32 STL_UninitCopy_GeomMeshElements(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(game::exe::fn::models::STL_UninitCopy_GeomMeshElements_00726a80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_726C20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00726C20, game::exe::fn::other::fn_726C20, 0, {a1, a2, a3}); }
inline s32 function_726C80(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00726C80, game::exe::fn::scene::fn_726C80, self, {a1, a2, a3}); }
inline s32 function_726D50(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00726D50, game::exe::fn::other::fn_726D50, self, {a1, a2, a3}); }
inline s32 STL_CopyBackward20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00728860, game::exe::fn::other::STL_CopyBackward20_00728860, 0, {a1, a2, a3}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, game::exe::fn::render::BSP_DebugDraw_LineRgbaFloats, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
