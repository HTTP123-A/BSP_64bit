// xscript5586b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5586b0_types.h"

namespace game::xscript5586b0 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 function_552F00(Word self) { return callVia<s32>(k3_00552F00, game::exe::fn::other::fn_552F00, self); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00553300, game::exe::fn::other::STL_allocator_allocate_00553300, self); }
inline Object_14* function_5536A0(Word self) { return callVia<Object_14*>(k3_005536A0, game::exe::fn::other::fn_5536A0, self); }
inline s32 STL_Tree_Lbound_StringSensitivity_N2C(Word self, Word a1) { return callVia<s32>(k3_00554920, game::exe::fn::other::STL_Tree_Lbound_StringSensitivity_N2C_00554920, self, {a1}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00556C90, game::exe::fn::other::STL_xlen_throw_00556c90, 0); }
inline s32 function_556D50() { return callVia<s32>(k3_00556D50, game::exe::fn::camera_and_input::fn_556D50, 0); }
inline bool TMPL_Vector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_00557250, game::exe::fn::other::TMPL_Vector_ConstructN_00557250, self, {a1}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557590, game::exe::fn::other::STL_CheckedWordVector_CopyConstruct_00557590, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 STL_StringSensitivityPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_005586B0, game::exe::fn::other::STL_StringSensitivityPair_Construct_005586B0, self, {a1, a2}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0055A3A0, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, self, edx_, {a1, a2}); }
inline Object_8* STL_Tree_InsertHint_StringSensitivity_N2C(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_0055A520, game::exe::fn::other::STL_Tree_InsertHint_StringSensitivity_N2C_0055A5, self, {a1, a2, a3, a4}); }
inline s32 TMPL_StringVectorRange_DestroyWrap(Word self, Word a1, Word a2) { return callVia<s32>(k3_0055AC60, game::exe::fn::other::TMPL_StringVectorRange_DestroyWrap_0055ac60, self, {a1, a2}); }
inline s32 STL_Fill20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0069B6F0, game::exe::fn::other::STL_Fill20_0069b6f0, 0, {a1, a2, a3}); }
inline Object_14* function_69C930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_14*>(k3_0069C930, game::exe::fn::camera_and_input::fn_69C930, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Tree_Lbound_StrKeyCI_N2C(Word self, Word a1) { return callVia<s32>(k3_0069CDB0, game::exe::fn::other::STL_Tree_Lbound_StrKeyCI_N2C_0069cdb0, self, {a1}); }
inline s32 function_69DCE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0069DCE0, game::exe::fn::other::fn_69DCE0, 0, {a1, a2, a3}); }
inline Object_14* function_69E1F0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_0069E1F0, game::exe::fn::camera_and_input::fn_69E1F0, self, {a1, a2, a3}); }
inline s32 STL_IntStringPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0069E680, game::exe::fn::other::STL_IntStringPair_Construct_0069E680, self, {a1, a2}); }
inline s32 STL_StringPresetPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0069E6E0, game::exe::fn::other::STL_StringPresetPair_Construct_0069E6E0, self, {a1, a2}); }
inline s32 function_69E750(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0069E750, game::exe::fn::camera_and_input::fn_69E750, self, {a1, a2, a3, a4, a5}); }
inline Object_14* function_69E900(Word self, Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_0069E900, game::exe::fn::other::fn_69E900, self, {a1, a2, a3}); }
inline s32 STL_CheckedInputDescriptorVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0069FF40, game::exe::fn::camera::STL_CheckedInputDescriptorVector_InsertCount_006, self, {a1, a2, a3, a4}); }
inline Object_25* STL_Tree_InsertHint_StrKeyCI_N2C(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_25*>(k3_006A15E0, game::exe::fn::other::STL_Tree_InsertHint_StrKeyCI_N2C_006a15e0, self, {a1, a2, a3, a4}); }
inline Object_30* STL_Tree_InsertHint_IntKey_N1C(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_30*>(k3_006A17E0, game::exe::fn::other::STL_Tree_InsertHint_IntKey_N1C_006a17e0, self, {a1, a2, a3, a4}); }
inline s32 STL_IntStringTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A1B70, game::exe::fn::other::STL_IntStringTree_EraseRange_N1C_006A1B70, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_IntStringTree_CopyConstruct_N1C(Word self, Word a1) { return callVia<s32>(k3_006A2930, game::exe::fn::other::STL_IntStringTree_CopyConstruct_N1C_006A2930, self, {a1}); }
inline s32 STL_CopyStringVectors(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A29C0, game::exe::fn::other::STL_CopyStringVectors_006a29c0, 0, {a1, a2, a3}); }
inline s32 STL_FillStringVectors(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A2A00, game::exe::fn::other::STL_FillStringVectors_006a2a00, 0, {a1, a2, a3}); }
inline s32 STL_StringVectorRange_TransferToEmpty(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006A3200, game::exe::fn::other::STL_StringVectorRange_TransferToEmpty_006A3200, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A3300, game::exe::fn::other::STL_SwapBackward_Vector16_006a3300, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_StringVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006A43A0, game::exe::fn::app::STL_UninitFillN_StringVector16_006a43a0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_StringVectorRange_TransferToEmpty_Thunk(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A4B50, game::exe::fn::other::STL_StringVectorRange_TransferToEmpty_Thunk_006a, self, {a1, a2, a3}); }
inline s32 STL_MoveBackward_Vector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A4B80, game::exe::fn::other::STL_MoveBackward_Vector16_006a4b80, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch_6A4C00(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A4C00, game::exe::fn::other::STL_TagDispatch_006a4c00, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A5170, game::exe::fn::other::STL_TagDispatch_006a5170, self, {a1, a2, a3}); }
inline s32 STL_CheckedStringVectorVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A5BF0, game::exe::fn::other::STL_CheckedStringVectorVector_EraseRange_006A5BF, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedStringVectorVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006A5C50, game::exe::fn::other::STL_CheckedStringVectorVector_InsertCount_006A5C, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedStringVectorVector_Clear(Word self) { return callVia<s32>(k3_006A6310, game::exe::fn::other::STL_CheckedStringVectorVector_Clear_006A6310, self); }
}
}
