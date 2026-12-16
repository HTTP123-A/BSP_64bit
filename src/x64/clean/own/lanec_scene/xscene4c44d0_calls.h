// xscene4c44d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4c44d0_types.h"

namespace game::xscene4c44d0 {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_C = 0xD582A8;   // "=[C]"
constexpr u32 kText_Lua = 0xD5829C;   // "Lua"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_main = 0xD582A0;   // "main"
constexpr u32 kText_tail = 0xD582B0;   // "tail"
constexpr u32 kText_tail_call = 0xD582B8;   // "=(tail call)"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u32& g_108FF34 = global<u32>(0x108FF34);
inline u32& g_108FF38 = global<u32>(0x108FF38);
inline Ref<Object_38>& g_108FF44 = global<Ref<Object_38>>(0x108FF44);
inline Ref<Object_38>& g_108FF48 = global<Ref<Object_38>>(0x108FF48);
namespace exe {
inline s32 luaD_growstack(Word self, Word edx_) { return callRegisters<s32>(0xA68D50, self, edx_); }
inline s32 currentline(Word edx_, Word eax_) { return callWith<s32>(0xA6AA60, {{&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 funcinfo(Word self, Word eax_) { return callWith<s32>(0xA6ACC0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 getobjname(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xA6B360, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 getfuncname(Word self, Word edi_, Word a1) { return callWith<s32>(0xA6B4F0, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 luaO_chunkid(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6BF80, self, edx_, {a1}); }
inline s32 function_A6F380(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA6F380, self, edx_, {a1}); }
inline Object_21* luaH_setnum(Word self, Word edx_, Word a1) { return callRegisters<Object_21*>(0xA6F640, self, edx_, {a1}); }
inline Object_38* STL_Record12_CopyForward(Word a1, Word a2, Word a3) { return call<Object_38*>(0xB6C360, 0, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_42* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_42*>(k3_00411700, 0x411700, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_Rotate_552340(Word self, Word a1) { return call<s32>(0x552340, self, {a1}); }
inline Object_42* STL_InputDeviceTree_Max(Word self) { return call<Object_42*>(0x552C50, self); }
inline Object_42* STL_InputDeviceTree_Min(Word self) { return call<Object_42*>(0x552C70, self); }
inline s32 STL_Tree_Rotate(Word self, Word a1) { return call<s32>(0x553F00, self, {a1}); }
inline s32 STL_InputDeviceIterator_Next(Word self) { return call<s32>(0x5540C0, self); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x55A3A0, self, edx_, {a1, a2}); }
inline s32 STL_InputDevicePair_Destroy(Word self) { return call<s32>(0x55B8B0, self); }
inline s32 STL_Tree_Lbound_StrKeyCI_N24(Word self, Word a1) { return call<s32>(0x69CE30, self, {a1}); }
inline Object_3* STL_Tree_AllocateHeadNode_N1C() { return call<Object_3*>(0x69D430, 0); }
inline s32 STL_IntStringTree_EraseRange_N1C(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A1B70, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ControllerNamePair_Destroy(Word self) { return call<s32>(0x6A2BB0, self); }
inline s32 STL_StringControllerNamesPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x6A3CB0, self, {a1, a2}); }
inline Object_4* STL_Tree_InsertHint_StringControllerNames_N24(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_4*>(0x6A6450, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_Assign_StringVector16(Word self, Word a1) { return call<s32>(0x6A6680, self, {a1}); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return call<s32>(0x6A6C60, 0, {a1, a2, a3}); }
inline s32 STL_SwapBackward_Vector16(Word a1, Word a2, Word a3) { return call<s32>(0x6A6E20, 0, {a1, a2, a3}); }
inline s32 STL_StringVectorGroupRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6A6EE0, self, edx_, {a1, a2}); }
inline s32 STL_UninitFillN_StringVectorVector16(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6A6FA0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_CheckedStringVectorGroups_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6A7630, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedStringVectorGroups_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x6A7690, self, {a1, a2, a3, a4}); }
inline s32 STL_NameVectorMap_LowerBound(Word self, Word a1) { return call<s32>(0x8E5BB0, self, {a1}); }
inline bool VehicleClass_DeriveConstantsDefault() { return callVia<bool>(k3_00951F20, 0x951F20, 0); }
}
}
