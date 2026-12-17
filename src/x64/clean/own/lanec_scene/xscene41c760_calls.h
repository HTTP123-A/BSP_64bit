// xscene41c760_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene41c760_types.h"

namespace game::xscene41c760 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
namespace exe {
inline s32 MaterialPassPairs_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B40C80, game::exe::fn::render::BSP_MaterialPassPairs_Reserve, self, {a1}); }
inline s32 VertexElementArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B47A30, game::exe::fn::render::BSP_VertexElementArray_Reserve, self, {a1}); }
inline s32 STL_AnimationNameTree_InitializeNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00B78F80, game::exe::fn::models::STL_AnimationNameTree_InitializeNode, self, {a1, a2, a3, a4, a5}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_4414B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004414B0, game::exe::fn::other::fn_4414B0, self, {a1, a2, a3}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline s32 function_47C090(Word self) { return callVia<s32>(k3_0047C090, game::exe::fn::ships::fn_47C090, self); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return callVia<s32>(k3_00484620, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, self, {a1}); }
inline s32 function_48D080(Word self, Word a1) { return callVia<s32>(k3_0048D080, game::exe::fn::other::fn_48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004990B0, game::exe::fn::other::STL_Tree_CopyConstruct_004990B0, self, {a1}); }
inline s32 function_499680(Word self, Word a1) { return callVia<s32>(k3_00499680, game::exe::fn::other::fn_499680, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return callVia<s32>(k3_0049DEC0, game::exe::fn::other::STL_Tree_CopyConstruct_0049DEC0, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 function_5804B0(Word self) { return callVia<s32>(k3_005804B0, game::exe::fn::scene::fn_5804B0, self); }
inline s32 function_589620() { return callVia<s32>(k3_00589620, game::exe::fn::scene::fn_589620, 0); }
inline bool TMPL_Vector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_0058A980, game::exe::fn::other::TMPL_Vector_ConstructN_0058a980, self, {a1}); }
inline Object_43* function_616640(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_43*>(k3_00616640, game::exe::fn::other::fn_616640, self, {a1, a2, a3, a4}); }
inline s32 STL_MoveWords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007247E0, game::exe::fn::other::STL_MoveWords_007247e0, 0, {a1, a2, a3}); }
inline s32 STL_MoveWords_724810(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00724810, game::exe::fn::other::STL_MoveWords_00724810, 0, {a1, a2, a3}); }
inline s32 function_725620(Word self) { return callVia<s32>(k3_00725620, game::exe::fn::scene::fn_725620, self); }
inline Object_18* GunLoopedEffectTree_LowerBound(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_00731C10, game::exe::fn::weapons::BSP_GunLoopedEffectTree_LowerBound, self, {a1, a2}); }
inline s32 function_828870(Word self) { return callVia<s32>(k3_00828870, game::exe::fn::ships::fn_828870, self); }
inline s32 function_82B970() { return callVia<s32>(k3_0082B970, game::exe::fn::ships::fn_82B970, 0); }
inline s32 ShipIdleRecord_Destruct(Word self) { return callVia<s32>(k3_0082E280, game::exe::fn::ships::BSP_ShipIdleRecord_Destruct, self); }
inline s32 ShipIdleRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0082E5A0, game::exe::fn::ships::BSP_ShipIdleRecord_CopyConstruct, self, {a1}); }
inline s32 STL_FillIdleRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082E660, game::exe::fn::other::STL_FillIdleRecords_0082E660, 0, {a1, a2, a3}); }
inline s32 function_82EDB0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082EDB0, game::exe::fn::other::fn_82EDB0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyIdleRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(game::exe::fn::app::STL_UninitializedCopyIdleRecords_0082EE30, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitializedFillNIdleRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0082EF40, game::exe::fn::app::STL_UninitializedFillNIdleRecords_0082EF40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82F260(Word a1, Word a2) { return callVia<s32>(k3_0082F260, game::exe::fn::ships::fn_82F260, 0, {a1, a2}); }
inline s32 STL_UninitializedFillNIdleRecordsWrap(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082F290, game::exe::fn::app::STL_UninitializedFillNIdleRecordsWrap_0082F290, self, {a1, a2, a3}); }
inline s32 function_82F480(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082F480, game::exe::fn::other::fn_82F480, self, {a1, a2, a3}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
}
}
