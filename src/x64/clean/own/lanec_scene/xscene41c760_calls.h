// xscene41c760_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene41c760_types.h"

namespace game::xscene41c760 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
namespace exe {
inline s32 MaterialPassPairs_Reserve(Word self, Word a1) { return call<s32>(0xB40C80, self, {a1}); }
inline s32 VertexElementArray_Reserve(Word self, Word a1) { return call<s32>(0xB47A30, self, {a1}); }
inline s32 STL_AnimationNameTree_InitializeNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB78F80, self, {a1, a2, a3, a4, a5}); }
inline Object_7* operator_new(Word a1) { return call<Object_7*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_4414B0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x4414B0, self, {a1, a2, a3}); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline s32 function_47C090(Word self) { return callVia<s32>(k3_0047C090, 0x47C090, self); }
inline s32 EffectReference_AdoptWithoutRetain(Word self, Word a1) { return call<s32>(0x484620, self, {a1}); }
inline s32 function_48D080(Word self, Word a1) { return call<s32>(0x48D080, self, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return call<s32>(0x4990B0, self, {a1}); }
inline s32 function_499680(Word self, Word a1) { return call<s32>(0x499680, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return call<s32>(0x49DEC0, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 function_5804B0(Word self) { return call<s32>(0x5804B0, self); }
inline s32 function_589620() { return callVia<s32>(k3_00589620, 0x589620, 0); }
inline bool TMPL_Vector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_0058A980, 0x58A980, self, {a1}); }
inline Object_43* function_616640(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_43*>(0x616640, self, {a1, a2, a3, a4}); }
inline s32 STL_MoveWords(Word a1, Word a2, Word a3) { return call<s32>(0x7247E0, 0, {a1, a2, a3}); }
inline s32 STL_MoveWords_724810(Word a1, Word a2, Word a3) { return call<s32>(0x724810, 0, {a1, a2, a3}); }
inline s32 function_725620(Word self) { return callVia<s32>(k3_00725620, 0x725620, self); }
inline Object_18* GunLoopedEffectTree_LowerBound(Word self, Word a1, Word a2) { return call<Object_18*>(0x731C10, self, {a1, a2}); }
inline s32 function_828870(Word self) { return call<s32>(0x828870, self); }
inline s32 function_82B970() { return callVia<s32>(k3_0082B970, 0x82B970, 0); }
inline s32 ShipIdleRecord_Destruct(Word self) { return callVia<s32>(k3_0082E280, 0x82E280, self); }
inline s32 ShipIdleRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0082E5A0, 0x82E5A0, self, {a1}); }
inline s32 STL_FillIdleRecords(Word a1, Word a2, Word a3) { return call<s32>(0x82E660, 0, {a1, a2, a3}); }
inline s32 function_82EDB0(Word a1, Word a2, Word a3) { return call<s32>(0x82EDB0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyIdleRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82EE30, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitializedFillNIdleRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82EF40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82F260(Word a1, Word a2) { return callVia<s32>(k3_0082F260, 0x82F260, 0, {a1, a2}); }
inline s32 STL_UninitializedFillNIdleRecordsWrap(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82F290, self, {a1, a2, a3}); }
inline s32 function_82F480(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82F480, self, {a1, a2, a3}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
