// xscene413330_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene413330_types.h"

namespace game::xscene413330 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline float& g_E18D64 = global<float>(0xE18D64);
inline float& g_E18D68 = global<float>(0xE18D68);
inline float& g_E18D6C = global<float>(0xE18D6C);
inline float& g_E18D70 = global<float>(0xE18D70);
inline u8& g_E18D74 = global<u8>(0xE18D74);
namespace exe {
inline s32 ResourceParserMap_LowerBound(Word self, Word a1) { return call<s32>(0xB7DF40, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_46* operator_new(Word a1) { return call<Object_46*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_allocate_48B(Word self) { return call<s32>(0x413330, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, 0x41E7A0, self); }
inline s32 function_420330() { return callVia<s32>(k3_00420330, 0x420330, 0); }
inline s32 function_422490(Word a1, Word a2) { return callVia<s32>(k3_00422490, 0x422490, 0, {a1, a2}); }
inline bool compare_cstring_key_casefold(Word self, Word edx_) { return callRegistersVia<bool>(k3_0043A610, 0x43A610, self, edx_); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 function_47BFF0(Word self) { return call<s32>(0x47BFF0, self); }
inline s32 TrafficRecord_Destruct(Word self) { return callVia<s32>(k3_0049F910, 0x49F910, self); }
inline s32 TrafficRecord_Copy(Word self, Word a1) { return callVia<s32>(k3_0049FA70, 0x49FA70, self, {a1}); }
inline s32 function_53D340(Word self) { return call<s32>(0x53D340, self); }
inline s32 function_557820(Word self, Word a1) { return callVia<s32>(k3_00557820, 0x557820, self, {a1}); }
inline s32 STL_Tree_Lbound_StrKeyCI_N2CB(Word self, Word a1) { return call<s32>(0x69CD50, self, {a1}); }
inline s32 STL_StringBitVectorPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x6A20D0, self, {a1, a2}); }
inline Object_31* STL_BitVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_31*>(0x6A47F0, self, {a1, a2, a3, a4}); }
inline s32 BotTaskRocket_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B6A40, 0x7B6A40, self, {a1, a2}); }
inline s32 function_8287B0(Word self) { return call<s32>(0x8287B0, self); }
inline s32 function_82B890() { return callVia<s32>(k3_0082B890, 0x82B890, 0); }
inline s32 TrafficRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0082DF00, 0x82DF00, self, {a1}); }
inline s32 STL_FillTrafficRecords(Word a1, Word a2, Word a3) { return call<s32>(0x82ED80, 0, {a1, a2, a3}); }
inline s32 function_82EEE0(Word a1, Word a2, Word a3) { return call<s32>(0x82EEE0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyTrafficRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82F030, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82F390(Word a1, Word a2) { return callVia<s32>(k3_0082F390, 0x82F390, 0, {a1, a2}); }
inline s32 function_82F440(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082F440, 0x82F440, self, {a1, a2, a3}); }
inline s32 function_82F870(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x82F870, self, {a1, a2, a3}); }
inline s32 SettingsRecord30_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00839800, 0x839800, self, {a1}); }
inline s32 function_839CE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839CE0, 0x839CE0, 0, {a1, a2, a3}); }
inline s32 function_839EE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x839EE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_839FA0(Word a1, Word a2, Word a3) { return call<s32>(0x839FA0, 0, {a1, a2, a3}); }
inline s32 function_83A7E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083A7E0, 0x83A7E0, self, {a1, a2, a3}); }
inline s32 function_83AA90(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x83AA90, self, {a1, a2, a3}); }
inline s32 STL_robot_registry_lower_bound(Word self, Word a1) { return call<s32>(0x8FE420, self, {a1}); }
}
}
