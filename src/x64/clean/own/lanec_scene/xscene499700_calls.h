// xscene499700_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene499700_types.h"

namespace game::xscene499700 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 memchr(Word a1, Word a2, Word a3) { return call<s32>(0xBFA700, 0, {a1, a2, a3}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x44F410, self, {a1, a2, a3, a4}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline s32 STL_CheckedBitVector_End(Word self, Word a1) { return call<s32>(0x48F290, self, {a1}); }
inline s32 STL_CheckedBitIterator_CopyAdvance(Word self, Word a1, Word a2) { return call<s32>(0x48F2E0, self, {a1, a2}); }
inline s32 function_492E50(Word self, Word a1) { return callVia<s32>(k3_00492E50, 0x492E50, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4954F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_496670(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00496670, 0x496670, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 STL_BitVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x499700, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_49CC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049CC50, 0x49CC50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<s32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline ReferencePointerRange* function_4C8CD0(Word a1, Word a2, Word a3) { return callVia<ReferencePointerRange*>(k3_004C8CD0, 0x4C8CD0, 0, {a1, a2, a3}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, 0x4CC760, self, edx_, {a1, a2}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 ReferencePointerRange_Release_Forward(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CF590, 0x4CF590, self, {a1, a2}); }
inline bool function_4D1840(Word self, Word a1) { return callVia<bool>(k3_004D1840, 0x4D1840, self, {a1}); }
inline s32 function_4D3A70(Word self) { return callVia<s32>(k3_004D3A70, 0x4D3A70, self); }
inline Object_5* function_4F7DB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_5*>(0x4F7DB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_541250(Word self) { return call<s32>(0x541250, self); }
inline bool InGameInterface_AllowsInput(Word self) { return call<bool>(0x604A20, self); }
inline s32 function_655670(Word self) { return call<s32>(0x655670, self); }
inline s32 function_662A00() { return callVia<s32>(k3_00662A00, 0x662A00, 0); }
inline s32 PodPointerArray_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(0x799350, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_81CF90(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x81CF90, self, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNShipyardNames(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x847210, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardNames(Word a1, Word a2, Word a3) { return call<s32>(0x8479F0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNShipyardNamesWrap(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x847CF0, self, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyShipyardNames(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x847EB0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_848560(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x848560, self, {a1, a2, a3}); }
inline s32 function_848590(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00848590, 0x848590, 0, {a1, a2, a3}); }
}
}
