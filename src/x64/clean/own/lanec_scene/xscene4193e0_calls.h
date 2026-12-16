// xscene4193e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4193e0_types.h"

namespace game::xscene4193e0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_GeomMeshElement = 0xCFDBC8;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 function_5804B0(Word self) { return call<s32>(0x5804B0, self); }
inline s32 function_589620() { return callVia<s32>(k3_00589620, 0x589620, 0); }
inline s32 STL_VectorU16_CopyConstruct(Word self, Word a1) { return call<s32>(0x58AAC0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 STL_ConstructGeomMeshElement(Word self, Word edx_) { return callRegisters<s32>(0x7267B0, self, edx_); }
inline s32 function_92CBF0(Word a1, Word a2, Word a3) { return call<s32>(0x92CBF0, 0, {a1, a2, a3}); }
inline Object_28* function_92F080(Word a1, Word a2, Word a3) { return call<Object_28*>(0x92F080, 0, {a1, a2, a3}); }
}
}
