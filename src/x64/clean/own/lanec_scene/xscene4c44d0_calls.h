// xscene4c44d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4c44d0_types.h"

namespace game::xscene4c44d0 {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_C = game::exe::var::rdata::rdata_D582A8;   // "=[C]"
constexpr u32 kText_Lua = game::exe::var::text::Lua;   // "Lua"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_main = game::exe::var::text::main;   // "main"
constexpr u32 kText_tail = game::exe::var::text::tail;   // "tail"
constexpr u32 kText_tail_call = game::exe::var::text::tail_call;   // "=(tail call)"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline u32& g_108FF34 = global<u32>(game::exe::var::data::data_108FF34);
inline u32& g_108FF38 = global<u32>(game::exe::var::data::data_108FF38);
inline Ref<Object_38>& g_108FF44 = global<Ref<Object_38>>(game::exe::var::data::data_108FF44);
inline Ref<Object_38>& g_108FF48 = global<Ref<Object_38>>(game::exe::var::data::data_108FF48);
namespace exe {
inline s32 luaD_growstack(Word self, Word edx_) { return callRegisters<s32>(game::exe::fn::script::luaD_growstack, self, edx_); }
inline s32 currentline(Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::currentline, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 funcinfo(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::funcinfo, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 getobjname(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::getobjname, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 getfuncname(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::other::getfuncname, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 luaO_chunkid(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6BF80, game::exe::fn::script::luaO_chunkid, self, edx_, {a1}); }
inline s32 function_A6F380(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A6F380, game::exe::fn::script::fn_A6F380, self, edx_, {a1}); }
inline Object_21* luaH_setnum(Word self, Word edx_, Word a1) { return callRegistersVia<Object_21*>(k3_00A6F640, game::exe::fn::script::luaH_setnum, self, edx_, {a1}); }
inline Object_38* STL_Record12_CopyForward(Word a1, Word a2, Word a3) { return callVia<Object_38*>(k3_00B6C360, game::exe::fn::other::STL_Record12_CopyForward_00B6C360, 0, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_42* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_42*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_Rotate_552340(Word self, Word a1) { return callVia<s32>(k3_00552340, game::exe::fn::other::STL_Tree_Rotate_00552340, self, {a1}); }
inline Object_42* STL_InputDeviceTree_Max(Word self) { return callVia<Object_42*>(k3_00552C50, game::exe::fn::camera::STL_InputDeviceTree_Max_00552c50, self); }
inline Object_42* STL_InputDeviceTree_Min(Word self) { return callVia<Object_42*>(k3_00552C70, game::exe::fn::camera::STL_InputDeviceTree_Min_00552c70, self); }
inline s32 STL_Tree_Rotate(Word self, Word a1) { return callVia<s32>(k3_00553F00, game::exe::fn::other::STL_Tree_Rotate_00553f00, self, {a1}); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return callVia<s32>(k3_005540C0, game::exe::fn::camera::STL_InputDeviceIterator_Next_005540C0, self); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0055A3A0, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, self, edx_, {a1, a2}); }
inline s32 STL_InputDevicePair_Destroy(Word self) { return callVia<s32>(k3_0055B8B0, game::exe::fn::camera::STL_InputDevicePair_Destroy_0055B8B0, self); }
inline s32 STL_Tree_Lbound_StrKeyCI_N24(Word self, Word a1) { return callVia<s32>(k3_0069CE30, game::exe::fn::other::STL_Tree_Lbound_StrKeyCI_N24_0069ce30, self, {a1}); }
inline Object_3* STL_Tree_AllocateHeadNode_N1C() { return callVia<Object_3*>(k3_0069D430, game::exe::fn::other::STL_Tree_AllocateHeadNode_N1C_0069D430, 0); }
inline s32 STL_IntStringTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A1B70, game::exe::fn::other::STL_IntStringTree_EraseRange_N1C_006A1B70, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ControllerNamePair_Destroy(Word self) { return callVia<s32>(k3_006A2BB0, game::exe::fn::other::STL_ControllerNamePair_Destroy_006A2BB0, self); }
inline s32 STL_StringControllerNamesPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006A3CB0, game::exe::fn::other::STL_StringControllerNamesPair_Construct_006A3CB0, self, {a1, a2}); }
inline Object_4* STL_Tree_InsertHint_StringControllerNames_N24(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_4*>(k3_006A6450, game::exe::fn::other::STL_Tree_InsertHint_StringControllerNames_N24_00, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_Assign_StringVector16(Word self, Word a1) { return callVia<s32>(k3_006A6680, game::exe::fn::other::STL_Vector_Assign_StringVector16_006a6680, self, {a1}); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A6C60, game::exe::fn::other::STL_inst_006a6c60, 0, {a1, a2, a3}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A6E20, game::exe::fn::other::STL_SwapBackward_Vector16_006a6e20, 0, {a1, a2, a3}); }
inline s32 STL_StringVectorGroupRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006A6EE0, game::exe::fn::other::STL_StringVectorGroupRange_Destroy_006A6EE0, self, edx_, {a1, a2}); }
inline s32 STL_UninitFillN_StringVectorVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006A6FA0, game::exe::fn::app::STL_UninitFillN_StringVectorVector16_006a6fa0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_CheckedStringVectorGroups_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006A7630, game::exe::fn::other::STL_CheckedStringVectorGroups_EraseRange_006A763, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedStringVectorGroups_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::STL_CheckedStringVectorGroups_InsertCount_006A76, self, {a1, a2, a3, a4}); }
inline s32 STL_NameVectorMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_008E5BB0, game::exe::fn::other::STL_NameVectorMap_LowerBound, self, {a1}); }
inline bool VehicleClass_DeriveConstantsDefault() { return callVia<bool>(k3_00951F20, game::exe::fn::planes::deriveOfVehicle, 0); }
}
}
