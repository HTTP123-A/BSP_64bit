// xphysics4080d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics4080d0_types.h"

namespace game::xphysics4080d0 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline s32& g_CE2218 = global<s32>(0xCE2218);
inline s32& g_109ED4C = global<s32>(0x109ED4C);
inline Ref<Ref<Object_7>>& g_109ED50 = global<Ref<Ref<Object_7>>>(0x109ED50);
inline s32& g_109ED54 = global<s32>(0x109ED54);
inline s32& g_109ED58 = global<s32>(0x109ED58);
inline s32& g_109ED5C = global<s32>(0x109ED5C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 StructuredNodeHandle_SkipU32(Word self) { return call<s32>(0xBE9A10, self); }
inline u32 StructuredNode_GetControlWord(Word self) { return callVia<u32>(k3_00BE9B20, 0xBE9B20, self); }
inline s32 StreamReader_ReadDwordAndDebit(Word self, Word a1) { return call<s32>(0xBF02A0, self, {a1}); }
inline Ref<Object_7>* operator_new(Word a1) { return call<Ref<Object_7>*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DYN_ConvexHull_Replace(Word self, Word a1, Word a2) { return callVia<s32>(k3_00C5DEB0, 0xC5DEB0, self, {a1, a2}); }
inline s32 Mit_PoolAllocator_20_128_PageConstruct(Word eax_, Word edi_) { return callWith<s32>(0x40DA40, {{&Cpu::eax, eax_}, {&Cpu::edi, edi_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline Object_25* STL_StringFloatMap_AllocateBlankNode() { return call<Object_25*>(0x443E20, 0); }
inline s32 STL_StringScalarTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x444B10, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return call<s32>(0x49DEC0, self, {a1}); }
inline Object_28* STL_GameTree_AllocateBlank() { return call<Object_28*>(0x4C2700, 0); }
inline s32 STL_IntOnlyTree_EraseRange_N14(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4CEF40, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x553260, self); }
inline s32 STL_WordVectorMap_LowerBound(Word self, Word a1) { return call<s32>(0x5548C0, self, {a1}); }
inline s32 STL_InputDeviceMap_LowerBound(Word self, Word a1) { return call<s32>(0x554980, self, {a1}); }
inline Object_22* function_554BE0() { return call<Object_22*>(0x554BE0, 0); }
inline Object_23* function_554C30() { return call<Object_23*>(0x554C30, 0); }
inline Object_24* function_554C80() { return call<Object_24*>(0x554C80, 0); }
inline Object_26* STL_IntScalarTreeMap_AllocateHead_N20() { return call<Object_26*>(0x554CD0, 0); }
inline Object_27* function_554D20() { return call<Object_27*>(0x554D20, 0); }
inline s32 STL_xlen_throw() { return call<s32>(0x556C20, 0); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557590, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_557670(Word self, Word a1) { return call<s32>(0x557670, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557BC0, self, {a1}); }
inline s32 STL_StringWordVectorTree_EraseRange_N28(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x559110, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringBitVectorTree_EraseRange_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x559280, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringDescriptorVectorTree_EraseRange_N28(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5599C0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_StringSensitivityTree_EraseRange_N2C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x559A90, self, {a1, a2, a3, a4, a5}); }
inline s32 function_559F30(Word self, Word a1) { return call<s32>(0x559F30, self, {a1}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x55A3A0, self, edx_, {a1, a2}); }
inline s32 function_55A770(Word self, Word a1) { return call<s32>(0x55A770, self, {a1}); }
inline s32 function_55A800(Word self, Word a1) { return call<s32>(0x55A800, self, {a1}); }
inline s32 function_55ABD0(Word self, Word a1) { return call<s32>(0x55ABD0, self, {a1}); }
inline s32 STL_CheckedStringVectorVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x55B150, self, {a1}); }
inline s32 STL_IntIntTreeTree_EraseRange_N20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x55B230, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_IntScalarTreeMap_CopyConstruct_N20(Word self, Word a1) { return call<s32>(0x55B400, self, {a1}); }
inline s32 STL_InputDevice_ConstructEmpty(Word self) { return call<s32>(0x55B520, self); }
inline s32 STL_InputDeviceRecord_Destroy(Word self) { return call<s32>(0x55B690, self); }
inline s32 STL_InputDevicePair_Destroy(Word self) { return call<s32>(0x55B8B0, self); }
inline s32 STL_InputDeviceRecord_CopyConstruct(Word self, Word a1) { return call<s32>(0x55B920, self, {a1}); }
inline s32 STL_InputDevicePair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x55BA80, self, {a1, a2}); }
inline Object_42* STL_InputDeviceMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_42*>(0x55BF00, self, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x696D40, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x6970B0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x697440, 0, {a1, a2, a3}); }
inline s32 STL_TagDispatch_697760(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x697760, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x697860, self, {a1, a2, a3}); }
inline s32 STL_StringWordVectorPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x6A1A20, self, {a1, a2}); }
inline Object_65* STL_WordVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_65*>(0x6A38B0, self, {a1, a2, a3, a4}); }
inline s32 ConvexObject_ComputeBounds(Word self, Word a1, Word a2) { return call<s32>(0x6F9EE0, self, {a1, a2}); }
inline s32 Unknown_ConvexPayloadArrays_Read(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x6FA7F0, self, edx_, {a1}); }
inline s32 Unknown_ConvexPayloadArrays_Read_6FA910(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x6FA910, self, edx_, {a1}); }
inline s32 ConvexObject_ReadVec3Array(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_006FAA20, 0x6FAA20, self, edx_, {a1}); }
inline s32 ConvexObject_ReadRecord14Array(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x6FACE0, self, edx_, {a1}); }
}
}
