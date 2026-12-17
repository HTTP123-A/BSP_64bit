// xscene484a10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene484a10e_types.h"

namespace game::xscene484a10e {
constexpr u32 kTable_ClassEntity37 = game::exe::var::rdata::rdata_CE6490;   // table of functions
constexpr u32 kTable_ClassEntity37_ = game::exe::var::rdata::rdata_CE646C;   // table of functions
constexpr u32 kTable_ListNode = game::exe::var::rdata::rdata_CE6600;   // table of functions
constexpr u32 kText_tH = game::exe::var::text::tH;   // "`tH"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline bool function_BF924E(Word a1) { return callVia<bool>(k3_00BF924E, game::exe::fn::other::fn_BF924E, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline Object_22* function_479BC0(Word self) { return callVia<Object_22*>(k3_00479BC0, game::exe::fn::scene::fn_479BC0, self); }
inline s32 VehicleVisualClass_GetOrCreate(Word self) { return callVia<s32>(k3_0047B3C0, game::exe::fn::other::BSP_VehicleVisualClass_GetOrCreate, self); }
inline s32 QuadTree_CellRangeForBounds(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0047BA40, game::exe::fn::other::BSP_QuadTree_CellRangeForBounds, self, {a1, a2, a3, a4, a5}); }
inline s32 function_480620(Word self) { return callVia<s32>(k3_00480620, game::exe::fn::other::fn_480620, self); }
inline s32 QuadTree_ResetCell(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484A10, game::exe::fn::other::BSP_QuadTree_ResetCell, self, {a1, a2}); }
inline s32 QuadTree_CollectNodes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484AE0, game::exe::fn::other::BSP_QuadTree_CollectNodes, self, {a1, a2}); }
inline s32 function_485290(Word self) { return callVia<s32>(k3_00485290, game::exe::fn::other::fn_485290, self); }
inline s32 ListNode_RemoveChild(Word self, Word a1) { return callVia<s32>(k3_004872D0, game::exe::fn::other::BSP_ListNode_RemoveChild, self, {a1}); }
inline s32 TrafficCellTree_UpdateVisibleCells(Word self, Word a1, Word a2) { return callVia<s32>(k3_00498C40, game::exe::fn::other::BSP_TrafficCellTree_UpdateVisibleCells, self, {a1, a2}); }
inline Object_20* SoldierClass_GetOrLoad(Word self) { return callVia<Object_20*>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline bool Game_IsAabbInView(Word self, Word a1) { return callVia<bool>(k3_004B48E0, game::exe::fn::scene::gameSees, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline s32 Entity_DestructBase(Word self) { return callVia<s32>(k3_00925780, game::exe::fn::ship::destructProp, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline VehicleVisualClass* VehicleClassRegistry_FindByName(Word self) { return callVia<VehicleVisualClass*>(k3_00965480, game::exe::fn::other::BSP_VehicleClassRegistry_FindByName, self); }
}
}
