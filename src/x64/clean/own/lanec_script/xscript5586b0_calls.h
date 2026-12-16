// xscript5586b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5586b0_types.h"

namespace game::xscript5586b0 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline s32 function_552F00(Word self) { return call<s32>(0x552F00, self); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x553300, self); }
inline Object_14* function_5536A0(Word self) { return call<Object_14*>(0x5536A0, self); }
inline s32 STL_Tree_Lbound_StringSensitivity_N2C(Word self, Word a1) { return call<s32>(0x554920, self, {a1}); }
inline s32 STL_xlen_throw() { return call<s32>(0x556C90, 0); }
inline s32 function_556D50() { return callVia<s32>(k3_00556D50, 0x556D50, 0); }
inline bool TMPL_Vector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_00557250, 0x557250, self, {a1}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557590, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 STL_StringSensitivityPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x5586B0, self, {a1, a2}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x55A3A0, self, edx_, {a1, a2}); }
inline Object_8* STL_Tree_InsertHint_StringSensitivity_N2C(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_8*>(0x55A520, self, {a1, a2, a3, a4}); }
inline s32 TMPL_StringVectorRange_DestroyWrap(Word self, Word a1, Word a2) { return callVia<s32>(k3_0055AC60, 0x55AC60, self, {a1, a2}); }
inline s32 STL_Fill20(Word a1, Word a2, Word a3) { return call<s32>(0x69B6F0, 0, {a1, a2, a3}); }
inline Object_14* function_69C930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_14*>(0x69C930, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Tree_Lbound_StrKeyCI_N2C(Word self, Word a1) { return call<s32>(0x69CDB0, self, {a1}); }
inline s32 function_69DCE0(Word a1, Word a2, Word a3) { return call<s32>(0x69DCE0, 0, {a1, a2, a3}); }
inline Object_14* function_69E1F0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_0069E1F0, 0x69E1F0, self, {a1, a2, a3}); }
inline s32 STL_IntStringPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x69E680, self, {a1, a2}); }
inline s32 STL_StringPresetPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x69E6E0, self, {a1, a2}); }
inline s32 function_69E750(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0069E750, 0x69E750, self, {a1, a2, a3, a4, a5}); }
inline Object_14* function_69E900(Word self, Word a1, Word a2, Word a3) { return call<Object_14*>(0x69E900, self, {a1, a2, a3}); }
inline s32 STL_CheckedInputDescriptorVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x69FF40, self, {a1, a2, a3, a4}); }
inline Object_25* STL_Tree_InsertHint_StrKeyCI_N2C(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_25*>(0x6A15E0, self, {a1, a2, a3, a4}); }
inline Object_30* STL_Tree_InsertHint_IntKey_N1C(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_30*>(0x6A17E0, self, {a1, a2, a3, a4}); }
inline s32 STL_IntStringTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A1B70, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_IntStringTree_CopyConstruct_N1C(Word self, Word a1) { return call<s32>(0x6A2930, self, {a1}); }
inline s32 STL_CopyStringVectors(Word a1, Word a2, Word a3) { return call<s32>(0x6A29C0, 0, {a1, a2, a3}); }
inline s32 STL_FillStringVectors(Word a1, Word a2, Word a3) { return call<s32>(0x6A2A00, 0, {a1, a2, a3}); }
inline s32 STL_StringVectorRange_TransferToEmpty(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6A3200, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return call<s32>(0x6A3300, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_StringVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6A43A0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_StringVectorRange_TransferToEmpty_Thunk(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6A4B50, self, {a1, a2, a3}); }
inline s32 STL_MoveBackward_Vector16(Word a1, Word a2, Word a3) { return call<s32>(0x6A4B80, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch_6A4C00(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6A4C00, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6A5170, self, {a1, a2, a3}); }
inline s32 STL_CheckedStringVectorVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A5BF0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedStringVectorVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x6A5C50, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedStringVectorVector_Clear(Word self) { return call<s32>(0x6A6310, self); }
}
}
