// xscene71fc20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene71fc20e_types.h"

namespace game::xscene71fc20e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CFD93C;   // table of functions
constexpr u32 kTable_RefHolderDB04 = game::exe::var::rdata::rdata_CFDB04;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_14>& g_E19BD8 = global<Ref<Object_14>>(game::exe::var::data::sortItems);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline u32 STL_Vector12_Allocate(Word self) { return callVia<u32>(k3_00415720, game::exe::fn::other::STL_Vector12_Allocate_00415720, self); }
inline s32 STL_Vector12_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00419900, game::exe::fn::app::STL_Vector12_UninitializedCopy_00419900, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, game::exe::fn::scene::fn_41F870, 0); }
inline s32 RefPtr_Assign(Word self, Word a1) { return callVia<s32>(k3_0071F110, game::exe::fn::other::BSP_RefPtr_Assign_0071f110, self, {a1}); }
inline s32 Vec3Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_0071F9F0, game::exe::fn::other::BSP_Vec3Vector_Assign, self, {a1}); }
inline s32 GeomMesh_RadixSortByAxis(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007230F0, game::exe::fn::models::BSP_GeomMesh_RadixSortByAxis, 0, {a1, a2, a3}); }
inline s32 GeomMeshPart_BuildTreeNode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007240E0, game::exe::fn::models::BSP_GeomMeshPart_BuildTreeNode, self, {a1, a2, a3}); }
inline s32 STL_UninitFillN6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00724900, game::exe::fn::app::STL_UninitFillN6_00724900, self, edx_, {a1, a2, a3, a4}); }
inline s32 PathSourceRef_CopyFrom(Word self, Word a1) { return callVia<s32>(k3_007B1BF0, game::exe::fn::other::BSP_PathSourceRef_CopyFrom, self, {a1}); }
inline s32 EntityPathSource_CreateForSlot(Word self, Word edx_) { return callRegistersVia<s32>(k3_007B2250, game::exe::fn::path::sourceFromPoints, self, edx_); }
}
}
