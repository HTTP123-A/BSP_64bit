// xphysics4080d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics4080d0_types.h"

namespace game::xphysics4080d0 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline s32& g_CE2218 = global<s32>(game::exe::var::imports::enterCriticalSection);
inline s32& g_109ED4C = global<s32>(game::exe::var::data::data_109ED4C);
inline Ref<Ref<Object_7>>& g_109ED50 = global<Ref<Ref<Object_7>>>(game::exe::var::data::data_109ED50);
inline s32& g_109ED54 = global<s32>(game::exe::var::data::data_109ED54);
inline s32& g_109ED58 = global<s32>(game::exe::var::data::data_109ED58);
inline s32& g_109ED5C = global<s32>(game::exe::var::data::data_109ED5C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StructuredNodeHandle_SkipU32(Word self) { return callVia<s32>(k3_00BE9A10, game::exe::fn::other::BSP_StructuredNodeHandle_SkipU32, self); }
inline u32 StructuredNode_GetControlWord(Word self) { return callVia<u32>(k3_00BE9B20, game::exe::fn::other::BSP_StructuredNode_GetControlWord, self); }
inline s32 StreamReader_ReadDwordAndDebit(Word self, Word a1) { return callVia<s32>(k3_00BF02A0, game::exe::fn::files::BSP_StreamReader_ReadDwordAndDebit, self, {a1}); }
inline Ref<Object_7>* operator_new(Word a1) { return call<Ref<Object_7>*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_ConvexHull_Replace(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C5DEB0, game::exe::fn::ships::DYN_ConvexHull_Replace_00C5DEB0, self, {a1, a2}); }
inline s32 Mit_PoolAllocator_20_128_PageConstruct(Word eax_, Word edi_) { return callWith<s32>(game::exe::fn::other::Mit_PoolAllocator_20_128_PageConstruct_0040DA40, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline Object_25* STL_StringFloatMap_AllocateBlankNode() { return callVia<Object_25*>(k3_00443E20, game::exe::fn::other::STL_StringFloatMap_AllocateBlankNode_00443e20, 0); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00444B10, game::exe::fn::stl::stringScalarTreeEraseRangeN1C, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0049DEC0, game::exe::fn::other::STL_Tree_CopyConstruct_0049DEC0, self, {a1}); }
inline Object_28* STL_GameTree_AllocateBlank() { return callVia<Object_28*>(k3_004C2700, game::exe::fn::other::STL_GameTree_AllocateBlank_004c2700, 0); }
inline s32 STL_IntOnlyTree_EraseRange_N14(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004CEF40, game::exe::fn::other::STL_IntOnlyTree_EraseRange_N14_004CEF40, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00553260, game::exe::fn::other::STL_allocator_allocate_00553260, self); }
inline s32 STL_WordVectorMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_005548C0, game::exe::fn::other::STL_WordVectorMap_LowerBound_005548C0, self, {a1}); }
inline s32 STL_InputDeviceMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00554980, game::exe::fn::camera::STL_InputDeviceMap_LowerBound_00554980, self, {a1}); }
inline Object_22* function_554BE0() { return callVia<Object_22*>(k3_00554BE0, game::exe::fn::other::fn_554BE0, 0); }
inline Object_23* function_554C30() { return callVia<Object_23*>(k3_00554C30, game::exe::fn::other::fn_554C30, 0); }
inline Object_24* function_554C80() { return callVia<Object_24*>(k3_00554C80, game::exe::fn::other::fn_554C80, 0); }
inline Object_26* STL_IntScalarTreeMap_AllocateHead_N20() { return callVia<Object_26*>(k3_00554CD0, game::exe::fn::other::STL_IntScalarTreeMap_AllocateHead_N20_00554CD0, 0); }
inline Object_27* function_554D20() { return callVia<Object_27*>(k3_00554D20, game::exe::fn::other::fn_554D20, 0); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00556C20, game::exe::fn::other::STL_xlen_throw_00556c20, 0); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557590, game::exe::fn::other::STL_CheckedWordVector_CopyConstruct_00557590, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_557670(Word self, Word a1) { return callVia<s32>(k3_00557670, game::exe::fn::other::STL_Tree_CopyConstruct_00557670, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 STL_StringWordVectorTree_EraseRange_N28(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00559110, game::exe::fn::other::STL_StringWordVectorTree_EraseRange_N28_00559110, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringBitVectorTree_EraseRange_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00559280, game::exe::fn::other::STL_StringBitVectorTree_EraseRange_N2C_00559280, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringDescriptorVectorTree_EraseRange_N28(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005599C0, game::exe::fn::script::STL_StringDescriptorVectorTree_EraseRange_N28_00, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringSensitivityTree_EraseRange_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00559A90, game::exe::fn::other::STL_StringSensitivityTree_EraseRange_N2C_00559A9, self, {a1, a2, a3, a4, a5}); }
inline s32 function_559F30(Word self, Word a1) { return callVia<s32>(k3_00559F30, game::exe::fn::other::fn_559F30, self, {a1}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0055A3A0, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, self, edx_, {a1, a2}); }
inline s32 function_55A770(Word self, Word a1) { return callVia<s32>(k3_0055A770, game::exe::fn::other::fn_55A770, self, {a1}); }
inline s32 function_55A800(Word self, Word a1) { return callVia<s32>(k3_0055A800, game::exe::fn::other::fn_55A800, self, {a1}); }
inline s32 function_55ABD0(Word self, Word a1) { return callVia<s32>(k3_0055ABD0, game::exe::fn::other::fn_55ABD0, self, {a1}); }
inline s32 STL_CheckedStringVectorVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0055B150, game::exe::fn::other::STL_CheckedStringVectorVector_CopyConstruct_0055, self, {a1}); }
inline s32 STL_IntIntTreeTree_EraseRange_N20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0055B230, game::exe::fn::other::STL_IntIntTreeTree_EraseRange_N20_0055B230, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_IntScalarTreeMap_CopyConstruct_N20(Word self, Word a1) { return callVia<s32>(k3_0055B400, game::exe::fn::other::STL_IntScalarTreeMap_CopyConstruct_N20_0055B400, self, {a1}); }
inline s32 STL_InputDevice_ConstructEmpty(Word self) { return callVia<s32>(k3_0055B520, game::exe::fn::camera::STL_InputDevice_ConstructEmpty_0055B520, self); }
inline s32 STL_InputDeviceRecord_Destroy(Word self) { return callVia<s32>(k3_0055B690, game::exe::fn::camera::STL_InputDeviceRecord_Destroy_0055B690, self); }
inline s32 STL_InputDevicePair_Destroy(Word self) { return callVia<s32>(k3_0055B8B0, game::exe::fn::camera::STL_InputDevicePair_Destroy_0055B8B0, self); }
inline s32 STL_InputDeviceRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0055B920, game::exe::fn::camera::STL_InputDeviceRecord_CopyConstruct_0055b920, self, {a1}); }
inline s32 STL_InputDevicePair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0055BA80, game::exe::fn::camera::STL_InputDevicePair_Construct_0055BA80, self, {a1, a2}); }
inline Object_42* STL_InputDeviceMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_42*>(k3_0055BF00, game::exe::fn::camera::STL_InputDeviceMap_InsertHint_0055BF00, self, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00696D40, game::exe::fn::app::STL_UninitCopy_00696d40, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006970B0, game::exe::fn::other::STL_Fill_006970b0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00697440, game::exe::fn::other::STL_CopyBackward_00697440, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch_697760(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00697760, game::exe::fn::other::STL_TagDispatch_00697760, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00697860, game::exe::fn::other::STL_TagDispatch_00697860, self, {a1, a2, a3}); }
inline s32 STL_StringWordVectorPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006A1A20, game::exe::fn::other::STL_StringWordVectorPair_Construct_006A1A20, self, {a1, a2}); }
inline Object_65* STL_WordVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_65*>(k3_006A38B0, game::exe::fn::other::STL_WordVectorMap_InsertHint_006A38B0, self, {a1, a2, a3, a4}); }
inline s32 ConvexObject_ComputeBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_006F9EE0, game::exe::fn::other::BSP_ConvexObject_ComputeBounds, self, {a1, a2}); }
inline s32 Unknown_ConvexPayloadArrays_Read(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_006FA7F0, game::exe::fn::weapons::Unknown_ConvexPayloadArrays_Read_006fa7f0, self, edx_, {a1}); }
inline s32 Unknown_ConvexPayloadArrays_Read_6FA910(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_006FA910, game::exe::fn::weapons::Unknown_ConvexPayloadArrays_Read_006fa910, self, edx_, {a1}); }
inline s32 ConvexObject_ReadVec3Array(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_006FAA20, game::exe::fn::other::BSP_ConvexObject_ReadVec3Array, self, edx_, {a1}); }
inline s32 ConvexObject_ReadRecord14Array(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_006FACE0, game::exe::fn::other::BSP_ConvexObject_ReadRecord14Array, self, edx_, {a1}); }
}
}
