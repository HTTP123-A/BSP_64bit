// xshared429070_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared429070_types.h"

namespace game::xshared429070 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, 0x428F50, self, {a1, a2}); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x42BF40, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x431F70, 0); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 STL_NativeStringRange_Assign(Word a1, Word a2, Word a3) { return call<s32>(0x48DA50, 0, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline Object_23* TMPL_Rec1C_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_23*>(0x51B9E0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_828810(Word self) { return call<s32>(0x828810, self); }
inline s32 STL_Fill40(Word a1, Word a2, Word a3) { return call<s32>(0x828A70, 0, {a1, a2, a3}); }
inline s32 function_829C90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00829C90, 0x829C90, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82AB30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AB30, 0x82AB30, 0, {a1, a2, a3}); }
inline s32 function_82AF10(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082AF10, 0x82AF10, self, {a1, a2, a3}); }
inline s32 function_82B350(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82B350, self, {a1, a2, a3}); }
inline s32 function_82B900() { return callVia<s32>(k3_0082B900, 0x82B900, 0); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 function_92CBA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CBA0, 0x92CBA0, 0, {a1, a2, a3}); }
inline s32 function_92F010(Word a1, Word a2, Word a3) { return call<s32>(0x92F010, 0, {a1, a2, a3}); }
inline s32 function_92F180(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0092F180, 0x92F180, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92F1C0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x92F1C0, self, edx_, {a1, a2, a3, a4}); }
}
}
