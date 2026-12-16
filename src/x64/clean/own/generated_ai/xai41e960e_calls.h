// xai41e960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai41e960e_types.h"

namespace game::xai41e960e {
constexpr u32 kTable_AvoidZoneManager = 0xCE38F4;   // table of functions
constexpr u32 kTable_AvoidZoneRegistry = 0xCE38E4;   // table of functions
constexpr u32 kTable_TerrainGridLayer = 0xCE38CC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E17620 = global<s32>(0xE17620);
inline s32& g_E17624 = global<s32>(0xE17624);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return call<s32>(0xC34F70, self, {a1}); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, 0xC37450, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_vector12_size(Word self) { return call<s32>(0x412350, self); }
inline s32 STL_allocate_12B(Word self) { return call<s32>(0x4133F0, self); }
inline s32 function_4195D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004195D0, 0x4195D0, 0, {a1, a2, a3}); }
inline s32 STL_Pod12Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x419990, self, edx_, {a1, a2, a3, a4}); }
inline Object_7* STL_List_BuyHeadNode() { return call<Object_7*>(0x41BF50, 0); }
inline s32 STL_Pod12Range_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x41C6E0, 0, {a1, a2, a3}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 STL_List_Tidy(Word self) { return call<s32>(0x41D710, self); }
inline s32 function_41DB10(Word a1, Word a2, Word a3) { return call<s32>(0x41DB10, 0, {a1, a2, a3}); }
inline s32 AvoidZoneRegistry_ClearLayers(Word self) { return callVia<s32>(k3_0041DED0, 0x41DED0, self); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x41E200, self); }
inline s32 function_41E590(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041E590, 0x41E590, self, {a1, a2, a3}); }
inline s32 AvoidZoneManager_ClearBodyAndHullCaches(Word self) { return callVia<s32>(k3_0041E960, 0x41E960, self); }
inline Object_11* function_41F3F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_11*>(k3_0041F3F0, 0x41F3F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_41F510(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x41F510, self, {a1, a2, a3}); }
inline s32 AvoidZoneManager_ClearGroups(Word self) { return callVia<s32>(k3_0041F600, 0x41F600, self); }
inline s32 function_420410() { return callVia<s32>(k3_00420410, 0x420410, 0); }
inline s32 function_4211D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004211D0, 0x4211D0, self, {a1, a2, a3, a4}); }
}
}
