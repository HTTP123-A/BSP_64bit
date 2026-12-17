// xshared48dfd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared48dfd0e_types.h"

namespace game::xshared48dfd0e {
constexpr u32 kFunction_thunk_STL_List_Tidy = game::exe::fn::other::thunk_STL_List_Tidy_00485430;
constexpr u32 kTable_Unknown = game::exe::var::rdata::rdata_CE66E0;   // table of functions
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_004859E0, game::exe::fn::other::BSP_PodPointerArray_Resize_004859e0, self, {a1}); }
inline s32 function_488B80(Word self, Word a1) { return callVia<s32>(k3_00488B80, game::exe::fn::shared::fn_488B80, self, {a1}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, game::exe::fn::other::BSP_ListNode_Destruct, self); }
inline s32 LandingTroop_KillAllMemberEntities(Word self) { return callVia<s32>(k3_0048C090, game::exe::fn::planes::BSP_LandingTroop_KillAllMemberEntities, self); }
inline s32 function_48D100(Word self, Word a1) { return callVia<s32>(k3_0048D100, game::exe::fn::scene::fn_48D100, self, {a1}); }
inline Object_7* EnumTable_FindNode(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_0048D4E0, game::exe::fn::other::BSP_EnumTable_FindNode, self, {a1, a2}); }
inline s32 TrafficPathSet_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_TrafficPathSet_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 STL_CheckedBitVector_End(Word self, Word a1) { return callVia<s32>(k3_0048F290, game::exe::fn::other::STL_CheckedBitVector_End_0048F290, self, {a1}); }
inline Object_11* STL_CheckedBitIterator_CopyAdvance(Word self, Word a1, Word a2) { return callVia<Object_11*>(k3_0048F2E0, game::exe::fn::other::STL_CheckedBitIterator_CopyAdvance_0048F2E0, self, {a1, a2}); }
inline s32 function_48F4E0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F4E0, game::exe::fn::shared::fn_48F4E0, self, {a1, a2}); }
inline s32 function_490CE0() { return callVia<s32>(k3_00490CE0, game::exe::fn::scene::fn_490CE0, 0); }
inline s32 function_4913B0(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004913B0, game::exe::fn::scene::fn_4913B0, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 STL_BitVector_CopyRange(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_004914E0, game::exe::fn::other::STL_BitVector_CopyRange_004914E0, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 STL_BitVector_CopyBackward(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_004916A0, game::exe::fn::other::STL_BitVector_CopyBackward_004916A0, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 function_494220(Word self, Word a1, Word a2) { return callVia<s32>(k3_00494220, game::exe::fn::other::fn_494220, self, {a1, a2}); }
inline s32 function_4946E0(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_004946E0, game::exe::fn::shared::fn_4946E0, 0, {a1, a2, a3, a4, a5, a6, a7}); }
inline Object_28* STL_Tree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_28*>(k3_00495570, game::exe::fn::other::STL_Tree_InsertHint_00495570, self, {a1, a2, a3, a4}); }
inline s32 function_496720(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00496720, game::exe::fn::scene::fn_496720, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 function_499AC0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00499AC0, game::exe::fn::shared::fn_499AC0, self, {a1, a2, a3, a4}); }
inline s32 function_49CC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049CC50, game::exe::fn::shared::fn_49CC50, self, {a1, a2, a3, a4, a5}); }
}
}
