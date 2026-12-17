// xscene499700_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene499700_types.h"

namespace game::xscene499700 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 memchr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFA700, game::exe::fn::other::memchr, 0, {a1, a2, a3}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 STL_CheckedNativeStringVector_InsertCount(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0044F410, game::exe::fn::other::STL_CheckedNativeStringVector_InsertCount_0044f4, self, {a1, a2, a3, a4}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 STL_CheckedBitVector_End(Word self, Word a1) { return callVia<s32>(k3_0048F290, game::exe::fn::other::STL_CheckedBitVector_End_0048F290, self, {a1}); }
inline s32 STL_CheckedBitIterator_CopyAdvance(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F2E0, game::exe::fn::other::STL_CheckedBitIterator_CopyAdvance_0048F2E0, self, {a1, a2}); }
inline s32 function_492E50(Word self, Word a1) { return callVia<s32>(k3_00492E50, game::exe::fn::ships::fn_492E50, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004954F0, game::exe::fn::other::STL_CheckedNativeStringVector_EraseRange_004954f, self, {a1, a2, a3, a4, a5}); }
inline s32 function_496670(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00496670, game::exe::fn::scene::fn_496670, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 STL_BitVector_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_00499700, game::exe::fn::other::STL_BitVector_Erase_00499700, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_49CC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049CC50, game::exe::fn::shared::fn_49CC50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline ReferencePointerRange* function_4C8CD0(Word a1, Word a2, Word a3) { return callVia<ReferencePointerRange*>(k3_004C8CD0, game::exe::fn::ships::fn_4C8CD0, 0, {a1, a2, a3}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 ReferencePointerRange_Release_Forward(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CF590, game::exe::fn::other::BSP_ReferencePointerRange_Release_Forward, self, {a1, a2}); }
inline bool function_4D1840(Word self, Word a1) { return callVia<bool>(k3_004D1840, game::exe::fn::ships::fn_4D1840, self, {a1}); }
inline s32 function_4D3A70(Word self) { return callVia<s32>(k3_004D3A70, game::exe::fn::ships::fn_4D3A70, self); }
inline Object_5* function_4F7DB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_5*>(k3_004F7DB0, game::exe::fn::menu::fn_4F7DB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_541250(Word self) { return callVia<s32>(k3_00541250, game::exe::fn::ships::fn_541250, self); }
inline bool InGameInterface_AllowsInput(Word self) { return callVia<bool>(k3_00604A20, game::exe::fn::camera::BSP_InGameInterface_AllowsInput, self); }
inline s32 function_655670(Word self) { return callVia<s32>(k3_00655670, game::exe::fn::ships::fn_655670, self); }
inline s32 function_662A00() { return callVia<s32>(k3_00662A00, game::exe::fn::ships::fn_662A00, 0); }
inline s32 PodPointerArray_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_PodPointerArray_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_81CF90(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0081CF90, game::exe::fn::other::fn_81CF90, self, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNShipyardNames(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00847210, game::exe::fn::ships::STL_UninitializedFillNShipyardNames_00847210, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardNames(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008479F0, game::exe::fn::ships::STL_FillShipyardNames_008479F0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillNShipyardNamesWrap(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00847CF0, game::exe::fn::ships::STL_UninitializedFillNShipyardNamesWrap_00847CF0, self, {a1, a2, a3}); }
inline s32 STL_UninitializedCopyShipyardNames(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00847EB0, game::exe::fn::ships::STL_UninitializedCopyShipyardNames_00847EB0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_848560(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00848560, game::exe::fn::other::fn_848560, self, {a1, a2, a3}); }
inline s32 function_848590(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00848590, game::exe::fn::ships::fn_848590, 0, {a1, a2, a3}); }
}
}
