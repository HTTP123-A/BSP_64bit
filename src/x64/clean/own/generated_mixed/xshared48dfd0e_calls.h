// xshared48dfd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared48dfd0e_types.h"

namespace game::xshared48dfd0e {
constexpr u32 kFunction_thunk_STL_List_Tidy = 0x488430;
constexpr u32 kTable_Unknown = 0xCE66E0;   // table of functions
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return call<s32>(0x4859E0, self, {a1}); }
inline s32 function_488B80(Word self, Word a1) { return callVia<s32>(k3_00488B80, 0x488B80, self, {a1}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, 0x489DD0, self); }
inline s32 LandingTroop_KillAllMemberEntities(Word self) { return callVia<s32>(k3_0048C090, 0x48C090, self); }
inline s32 function_48D100(Word self, Word a1) { return callVia<s32>(k3_0048D100, 0x48D100, self, {a1}); }
inline Object_7* EnumTable_FindNode(Word self, Word a1, Word a2) { return call<Object_7*>(0x48D4E0, self, {a1, a2}); }
inline s32 TrafficPathSet_Destruct(Word self, Word ebx_) { return callWith<s32>(0x48EE90, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_CheckedBitVector_End(Word self, Word a1) { return call<s32>(0x48F290, self, {a1}); }
inline Object_11* STL_CheckedBitIterator_CopyAdvance(Word self, Word a1, Word a2) { return call<Object_11*>(0x48F2E0, self, {a1, a2}); }
inline s32 function_48F4E0(Word self, Word a1, Word a2) { return call<s32>(0x48F4E0, self, {a1, a2}); }
inline s32 function_490CE0() { return callVia<s32>(k3_00490CE0, 0x490CE0, 0); }
inline s32 function_4913B0(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004913B0, 0x4913B0, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_BitVector_CopyRange(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(0x4914E0, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 STL_BitVector_CopyBackward(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return call<s32>(0x4916A0, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 function_494220(Word self, Word a1, Word a2) { return call<s32>(0x494220, self, {a1, a2}); }
inline s32 function_4946E0(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004946E0, 0x4946E0, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_28* STL_Tree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_28*>(0x495570, self, {a1, a2, a3, a4}); }
inline s32 function_496720(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00496720, 0x496720, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 function_499AC0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00499AC0, 0x499AC0, self, {a1, a2, a3, a4}); }
inline s32 function_49CC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049CC50, 0x49CC50, self, {a1, a2, a3, a4, a5}); }
}
}
