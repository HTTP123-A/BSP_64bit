// xscene4c2ce0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4c2ce0_types.h"

namespace game::xscene4c2ce0 {
constexpr u32 kImport_xlive_72 = 0xCE2650;   // import
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_invalid_vector_T_subscript = 0xCEB66C;   // "invalid vector<T> subscript"
inline u32* const table_D657C0 = &global<u32>(0xD657C0);
inline u32* const table_D65BC0 = &global<u32>(0xD65BC0);
inline u32* const table_D65FC0 = &global<u32>(0xD65FC0);
inline u32* const table_D663C0 = &global<u32>(0xD663C0);
inline s32& g_109DB70 = global<s32>(0x109DB70);
namespace exe {
inline s32 function_BCD860(Word self, Word edx_, Word eax_) { return callWith<s32>(0xBCD860, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline Object_10* bi_flush(Word eax_) { return callWith<Object_10*>(0xBCEF40, {{&Cpu::eax, eax_}}, {}); }
inline Object_11* bi_windup(Word eax_) { return callWith<Object_11*>(0xBCEFC0, {{&Cpu::eax, eax_}}, {}); }
inline Object_11* copy_block(Word self, Word edx_, Word eax_, Word a1) { return callWith<Object_11*>(0xBCF040, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LowerBoundNativeFileStorePendingName(Word self, Word a1) { return call<s32>(0xBE5530, self, {a1}); }
inline s32 DebugFeatureRecordArray_Reserve_Provisional(Word self, Word a1) { return call<s32>(0xBE8DF0, self, {a1}); }
inline s32 DebugFeatureRecordArray_Resize_Provisional(Word self, Word a1) { return call<s32>(0xBE8F30, self, {a1}); }
inline Object_30* operator_new(Word a1) { return call<Object_30*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_15* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_15*>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_Vector_ThrowSubscript() { return call<s32>(0x504EA0, 0); }
inline s32 STL_ControllerNamePair_Destroy(Word self) { return call<s32>(0x6A2BB0, self); }
inline s32 STL_ControllerNameTree_DestroySubtree(Word self, Word a1) { return call<s32>(0x6A62D0, self, {a1}); }
inline s32 STL_Tree_Rotate_750CD0(Word self, Word a1) { return call<s32>(0x750CD0, self, {a1}); }
inline Object_15* STL_Tree_Max(Word self) { return call<Object_15*>(0x750DE0, self); }
inline Object_15* STL_Tree_Min(Word self) { return call<Object_15*>(0x750E00, self); }
inline s32 STL_TreeIter_Inc(Word self) { return call<s32>(0x750F00, self); }
inline s32 STL_Tree_Rotate(Word self, Word a1) { return call<s32>(0x751670, self, {a1}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x752900, self, edx_, {a1, a2}); }
inline s32 STL_inst_754F00(Word self, Word a1) { return call<s32>(0x754F00, self, {a1}); }
inline s32 function_78BA20(Word self, Word a1) { return call<s32>(0x78BA20, self, {a1}); }
}
}
