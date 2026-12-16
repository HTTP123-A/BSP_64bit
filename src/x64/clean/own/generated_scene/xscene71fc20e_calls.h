// xscene71fc20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene71fc20e_types.h"

namespace game::xscene71fc20e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_CG = 0xCFD93C;   // table of functions
constexpr u32 kTable_RefHolderDB04 = 0xCFDB04;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_14>& g_E19BD8 = global<Ref<Object_14>>(0xE19BD8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline u32 STL_Vector12_Allocate(Word self) { return call<u32>(0x415720, self); }
inline s32 STL_Vector12_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x419900, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, 0x41F870, 0); }
inline s32 RefPtr_Assign(Word self, Word a1) { return callVia<s32>(k3_0071F110, 0x71F110, self, {a1}); }
inline s32 Vec3Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_0071F9F0, 0x71F9F0, self, {a1}); }
inline s32 GeomMesh_RadixSortByAxis(Word a1, Word a2, Word a3) { return call<s32>(0x7230F0, 0, {a1, a2, a3}); }
inline s32 GeomMeshPart_BuildTreeNode(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7240E0, self, {a1, a2, a3}); }
inline s32 STL_UninitFillN6(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x724900, self, edx_, {a1, a2, a3, a4}); }
inline s32 PathSourceRef_CopyFrom(Word self, Word a1) { return callVia<s32>(k3_007B1BF0, 0x7B1BF0, self, {a1}); }
inline s32 EntityPathSource_CreateForSlot(Word self, Word edx_) { return callRegistersVia<s32>(k3_007B2250, 0x7B2250, self, edx_); }
}
}
