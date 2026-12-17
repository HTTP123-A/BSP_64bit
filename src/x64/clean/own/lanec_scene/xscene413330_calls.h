// xscene413330_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene413330_types.h"

namespace game::xscene413330 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline float& g_E18D64 = global<float>(game::exe::var::data::data_E18D64);
inline float& g_E18D68 = global<float>(game::exe::var::data::data_E18D68);
inline float& g_E18D6C = global<float>(game::exe::var::data::data_E18D6C);
inline float& g_E18D70 = global<float>(game::exe::var::data::data_E18D70);
inline u8& g_E18D74 = global<u8>(game::exe::var::data::data_E18D74);
namespace exe {
inline s32 ResourceParserMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00B7DF40, game::exe::fn::files::BSP_ResourceParserMap_LowerBound, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_46* operator_new(Word a1) { return call<Object_46*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_allocate_48B(Word self) { return callVia<s32>(k3_00413330, game::exe::fn::other::STL_allocate_48B_00413330, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CountedRecord_Destruct(Word self) { return callVia<s32>(k3_0041E7A0, game::exe::fn::other::BSP_CountedRecord_Destruct, self); }
inline s32 function_420330() { return callVia<s32>(k3_00420330, game::exe::fn::script::fn_420330, 0); }
inline s32 function_422490(Word a1, Word a2) { return callVia<s32>(k3_00422490, game::exe::fn::script::fn_422490, 0, {a1, a2}); }
inline bool compare_cstring_key_casefold(Word self, Word edx_) { return callRegistersVia<bool>(k3_0043A610, game::exe::fn::other::compare_cstring_key_casefold_0043a610, self, edx_); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 function_47BFF0(Word self) { return callVia<s32>(k3_0047BFF0, game::exe::fn::other::fn_47BFF0, self); }
inline s32 TrafficRecord_Destruct(Word self) { return callVia<s32>(k3_0049F910, game::exe::fn::other::BSP_TrafficRecord_Destruct, self); }
inline s32 TrafficRecord_Copy(Word self, Word a1) { return callVia<s32>(k3_0049FA70, game::exe::fn::other::BSP_TrafficRecord_Copy, self, {a1}); }
inline s32 function_53D340(Word self) { return callVia<s32>(k3_0053D340, game::exe::fn::other::fn_53D340, self); }
inline s32 function_557820(Word self, Word a1) { return callVia<s32>(k3_00557820, game::exe::fn::scene::fn_557820, self, {a1}); }
inline s32 STL_Tree_Lbound_StrKeyCI_N2CB(Word self, Word a1) { return callVia<s32>(k3_0069CD50, game::exe::fn::other::STL_Tree_Lbound_StrKeyCI_N2CB_0069cd50, self, {a1}); }
inline s32 STL_StringBitVectorPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006A20D0, game::exe::fn::other::STL_StringBitVectorPair_Construct_006A20D0, self, {a1, a2}); }
inline Object_31* STL_BitVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_31*>(k3_006A47F0, game::exe::fn::other::STL_BitVectorMap_InsertHint_006A47F0, self, {a1, a2, a3, a4}); }
inline s32 BotTaskRocket_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B6A40, game::exe::fn::weapons::BSP_BotTaskRocket_Construct, self, {a1, a2}); }
inline s32 function_8287B0(Word self) { return callVia<s32>(k3_008287B0, game::exe::fn::ships::fn_8287B0, self); }
inline s32 function_82B890() { return callVia<s32>(k3_0082B890, game::exe::fn::ships::fn_82B890, 0); }
inline s32 TrafficRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0082DF00, game::exe::fn::other::BSP_TrafficRecord_Assign, self, {a1}); }
inline s32 STL_FillTrafficRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082ED80, game::exe::fn::other::STL_FillTrafficRecords_0082ED80, 0, {a1, a2, a3}); }
inline s32 function_82EEE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082EEE0, game::exe::fn::other::fn_82EEE0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyTrafficRecords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0082F030, game::exe::fn::app::STL_UninitializedCopyTrafficRecords_0082F030, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_82F390(Word a1, Word a2) { return callVia<s32>(k3_0082F390, game::exe::fn::ships::fn_82F390, 0, {a1, a2}); }
inline s32 function_82F440(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082F440, game::exe::fn::ships::fn_82F440, self, {a1, a2, a3}); }
inline s32 function_82F870(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0082F870, game::exe::fn::other::fn_82F870, self, {a1, a2, a3}); }
inline s32 SettingsRecord30_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00839800, game::exe::fn::other::BSP_SettingsRecord30_CopyConstruct, self, {a1}); }
inline s32 function_839CE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839CE0, game::exe::fn::script::fn_839CE0, 0, {a1, a2, a3}); }
inline s32 function_839EE0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00839EE0, game::exe::fn::other::fn_839EE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_839FA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839FA0, game::exe::fn::other::fn_839FA0, 0, {a1, a2, a3}); }
inline s32 function_83A7E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083A7E0, game::exe::fn::script::fn_83A7E0, self, {a1, a2, a3}); }
inline s32 function_83AA90(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083AA90, game::exe::fn::other::fn_83AA90, self, {a1, a2, a3}); }
inline s32 STL_robot_registry_lower_bound(Word self, Word a1) { return callVia<s32>(k3_008FE420, game::exe::fn::ai::STL_robot_registry_lower_bound_008fe420, self, {a1}); }
}
}
