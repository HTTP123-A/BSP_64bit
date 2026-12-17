// xshared429070_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared429070_types.h"

namespace game::xshared429070 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_0042BF40, game::exe::fn::other::STL_allocator_allocate_0042bf40, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00431F70, game::exe::fn::other::STL_xlen_throw_00431f70, 0); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 STL_NativeStringRange_Assign(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048DA50, game::exe::fn::other::STL_NativeStringRange_Assign_0048da50, 0, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
inline Object_23* TMPL_Rec1C_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_23*>(k3_0051B9E0, game::exe::fn::other::TMPL_Rec1C_Construct_0051b9e0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_828810(Word self) { return callVia<s32>(k3_00828810, game::exe::fn::ships::fn_828810, self); }
inline s32 STL_Fill40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00828A70, game::exe::fn::other::STL_Fill40_00828A70, 0, {a1, a2, a3}); }
inline s32 function_829C90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00829C90, game::exe::fn::ships::fn_829C90, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82AB30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AB30, game::exe::fn::ships::fn_82AB30, 0, {a1, a2, a3}); }
inline s32 function_82AF10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AF10, game::exe::fn::ships::fn_82AF10, self, {a1, a2, a3}); }
inline s32 function_82B350(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082B350, game::exe::fn::other::fn_82B350, self, {a1, a2, a3}); }
inline s32 function_82B900() { return callVia<s32>(k3_0082B900, game::exe::fn::ships::fn_82B900, 0); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 function_92CBA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CBA0, game::exe::fn::ships::fn_92CBA0, 0, {a1, a2, a3}); }
inline s32 function_92F010(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092F010, game::exe::fn::ships::fn_92F010, 0, {a1, a2, a3}); }
inline s32 function_92F180(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0092F180, game::exe::fn::ships::fn_92F180, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92F1C0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0092F1C0, game::exe::fn::effects::fn_92F1C0, self, edx_, {a1, a2, a3, a4}); }
}
}
