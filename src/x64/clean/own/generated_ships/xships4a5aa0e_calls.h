// xships4a5aa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4a5aa0e_types.h"

namespace game::xships4a5aa0e {
constexpr u32 kTable_ShipPart = game::exe::var::rdata::rdata_CE6E10;   // table of functions
constexpr u32 kTable_ShipPartClass = game::exe::var::rdata::rdata_CE6F34;   // table of functions
constexpr u32 kTable_ShipPart_ = game::exe::var::rdata::rdata_CE6DF8;   // table of functions
constexpr u32 kTable_ShipPart__ = game::exe::var::rdata::rdata_CE6DF0;   // table of functions
constexpr u32 kText_PkJ = game::exe::var::text::PkJ;   // "PkJ"
constexpr u32 kText_pkJ = game::exe::var::text::pkJ;   // "pkJ"
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 TrafficGroup_FlushPendingVisibility(Word self) { return callVia<s32>(k3_00487940, game::exe::fn::other::BSP_TrafficGroup_FlushPendingVisibility, self); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, game::exe::fn::other::BSP_ListNode_Destruct, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, game::exe::fn::other::NamedClassBase_Construct_00489E60, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return callVia<s32>(k3_00489F30, game::exe::fn::ship::createBuoy, self); }
inline Object_4* STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<Object_4*>(k3_0048CF20, game::exe::fn::other::STL_Tree_Find_0048cf20, self, {a1, a2}); }
inline s32 STL_Tree_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00491F40, game::exe::fn::other::STL_Tree_EraseIterator_00491f40, self, {a1, a2, a3}); }
inline s32 UnitPathRuntime_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004A5470, game::exe::fn::other::BSP_UnitPathRuntime_Construct, self, {a1, a2, a3}); }
inline Object_2* function_4A5750(Word self, Word a1) { return callVia<Object_2*>(k3_004A5750, game::exe::fn::scene::fn_4A5750, self, {a1}); }
inline s32 function_4A5B30(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A5B30, game::exe::fn::scene::fn_4A5B30, self, {a1, a2}); }
inline s32 OwnedPathRuntime_Destruct(Word self) { return callVia<s32>(k3_004A6510, game::exe::fn::other::BSP_OwnedPathRuntime_Destruct, self); }
inline MissionEntity* PathObject_GetEntity(Word self) { return callVia<MissionEntity*>(k3_007ACA30, game::exe::fn::other::BSP_PathObject_GetEntity, self); }
inline float function_7B05E0(Word self, Word a1) { return callFloatVia(k3_007B05E0, game::exe::fn::shared::fn_7B05E0, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
