// xships4a5aa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4a5aa0e_types.h"

namespace game::xships4a5aa0e {
constexpr u32 kTable_ShipPart = 0xCE6E10;   // table of functions
constexpr u32 kTable_ShipPartClass = 0xCE6F34;   // table of functions
constexpr u32 kTable_ShipPart_ = 0xCE6DF8;   // table of functions
constexpr u32 kTable_ShipPart__ = 0xCE6DF0;   // table of functions
constexpr u32 kText_PkJ = 0xCE69D4;   // "PkJ"
constexpr u32 kText_pkJ = 0xCE6A68;   // "pkJ"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 TrafficGroup_FlushPendingVisibility(Word self) { return callVia<s32>(k3_00487940, 0x487940, self); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, 0x489DD0, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return call<s32>(0x489F30, self); }
inline Object_4* STL_Tree_Find(Word self, Word a1, Word a2) { return call<Object_4*>(0x48CF20, self, {a1, a2}); }
inline s32 STL_Tree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x491F40, self, {a1, a2, a3}); }
inline s32 UnitPathRuntime_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004A5470, 0x4A5470, self, {a1, a2, a3}); }
inline Object_2* function_4A5750(Word self, Word a1) { return callVia<Object_2*>(k3_004A5750, 0x4A5750, self, {a1}); }
inline s32 function_4A5B30(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A5B30, 0x4A5B30, self, {a1, a2}); }
inline s32 OwnedPathRuntime_Destruct(Word self) { return callVia<s32>(k3_004A6510, 0x4A6510, self); }
inline MissionEntity* PathObject_GetEntity(Word self) { return call<MissionEntity*>(0x7ACA30, self); }
inline float function_7B05E0(Word self, Word a1) { return callFloatVia(k3_007B05E0, 0x7B05E0, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
