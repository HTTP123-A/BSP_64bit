// xscene4c2ce0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4c2ce0_types.h"

namespace game::xscene4c2ce0 {
constexpr u32 kImport_xlive_72 = game::exe::var::import::xlive_ordinal_72;   // import
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_invalid_vector_T_subscript = game::exe::var::text::invalid_vector_T_subscript;   // "invalid vector<T> subscript"
inline u32* const table_D657C0 = &global<u32>(game::exe::var::rdata::rdata_D657C0);
inline u32* const table_D65BC0 = &global<u32>(game::exe::var::rdata::rdata_D65BC0);
inline u32* const table_D65FC0 = &global<u32>(game::exe::var::rdata::rdata_D65FC0);
inline u32* const table_D663C0 = &global<u32>(game::exe::var::rdata::rdata_D663C0);
inline s32& g_109DB70 = global<s32>(game::exe::var::data::data_109DB70);
namespace exe {
inline s32 function_BCD860(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::scene::fn_BCD860, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline Object_10* bi_flush(Word eax_) { return callWith<Object_10*>(game::exe::fn::other::bi_flush, {{&Cpu::eax, eax_}}, {}); }
inline Object_11* bi_windup(Word eax_) { return callWith<Object_11*>(game::exe::fn::other::bi_windup, {{&Cpu::eax, eax_}}, {}); }
inline Object_11* copy_block(Word self, Word edx_, Word eax_, Word a1) { return callWith<Object_11*>(game::exe::fn::other::copy_block, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LowerBoundNativeFileStorePendingName(Word self, Word a1) { return callVia<s32>(k3_00BE5530, game::exe::fn::files::BSP_LowerBoundNativeFileStorePendingName, self, {a1}); }
inline s32 DebugFeatureRecordArray_Reserve_Provisional(Word self, Word a1) { return callVia<s32>(k3_00BE8DF0, game::exe::fn::other::BSP_DebugFeatureRecordArray_Reserve_Provisional, self, {a1}); }
inline s32 DebugFeatureRecordArray_Resize_Provisional(Word self, Word a1) { return callVia<s32>(k3_00BE8F30, game::exe::fn::other::BSP_DebugFeatureRecordArray_Resize_Provisional, self, {a1}); }
inline Object_30* operator_new(Word a1) { return call<Object_30*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_15* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_15*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_Vector_ThrowSubscript() { return callVia<s32>(k3_00504EA0, game::exe::fn::script::STL_Vector_ThrowSubscript_00504ea0, 0); }
inline s32 STL_ControllerNamePair_Destroy(Word self) { return callVia<s32>(k3_006A2BB0, game::exe::fn::other::STL_ControllerNamePair_Destroy_006A2BB0, self); }
inline s32 STL_ControllerNameTree_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_006A62D0, game::exe::fn::other::STL_ControllerNameTree_DestroySubtree_006A62D0, self, {a1}); }
inline s32 STL_Tree_Rotate_750CD0(Word self, Word a1) { return callVia<s32>(k3_00750CD0, game::exe::fn::other::STL_Tree_Rotate_00750cd0, self, {a1}); }
inline Object_15* STL_Tree_Max(Word self) { return callVia<Object_15*>(k3_00750DE0, game::exe::fn::other::STL_Tree_Max_00750de0, self); }
inline Object_15* STL_Tree_Min(Word self) { return callVia<Object_15*>(k3_00750E00, game::exe::fn::other::STL_Tree_Min_00750e00, self); }
inline s32 STL_TreeIter_Inc(Word self) { return callVia<s32>(k3_00750F00, game::exe::fn::other::STL_TreeIter_Inc_00750f00, self); }
inline s32 STL_Tree_Rotate(Word self, Word a1) { return callVia<s32>(k3_00751670, game::exe::fn::other::STL_Tree_Rotate_00751670, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::STL_inst_00752900, self, edx_, {a1, a2}); }
inline s32 STL_inst_754F00(Word self, Word a1) { return callVia<s32>(k3_00754F00, game::exe::fn::other::STL_inst_00754f00, self, {a1}); }
inline s32 function_78BA20(Word self, Word a1) { return callVia<s32>(k3_0078BA20, game::exe::fn::network::fn_78BA20, self, {a1}); }
}
}
