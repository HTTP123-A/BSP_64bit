// xscene484a10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene484a10e_types.h"

namespace game::xscene484a10e {
constexpr u32 kTable_ClassEntity37 = 0xCE6490;   // table of functions
constexpr u32 kTable_ClassEntity37_ = 0xCE646C;   // table of functions
constexpr u32 kTable_ListNode = 0xCE6600;   // table of functions
constexpr u32 kText_tH = 0xCE6474;   // "`tH"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline bool function_BF924E(Word a1) { return call<bool>(0xBF924E, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline Object_22* function_479BC0(Word self) { return call<Object_22*>(0x479BC0, self); }
inline s32 VehicleVisualClass_GetOrCreate(Word self) { return callVia<s32>(k3_0047B3C0, 0x47B3C0, self); }
inline s32 QuadTree_CellRangeForBounds(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0047BA40, 0x47BA40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_480620(Word self) { return call<s32>(0x480620, self); }
inline s32 QuadTree_ResetCell(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484A10, 0x484A10, self, {a1, a2}); }
inline s32 QuadTree_CollectNodes(Word self, Word a1, Word a2) { return callVia<s32>(k3_00484AE0, 0x484AE0, self, {a1, a2}); }
inline s32 function_485290(Word self) { return call<s32>(0x485290, self); }
inline s32 ListNode_RemoveChild(Word self, Word a1) { return callVia<s32>(k3_004872D0, 0x4872D0, self, {a1}); }
inline s32 TrafficCellTree_UpdateVisibleCells(Word self, Word a1, Word a2) { return callVia<s32>(k3_00498C40, 0x498C40, self, {a1, a2}); }
inline Object_20* SoldierClass_GetOrLoad(Word self) { return callVia<Object_20*>(k3_004B1400, 0x4B1400, self); }
inline bool Game_IsAabbInView(Word self, Word a1) { return call<bool>(0x4B48E0, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 Entity_DestructBase(Word self) { return call<s32>(0x925780, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline VehicleVisualClass* VehicleClassRegistry_FindByName(Word self) { return call<VehicleVisualClass*>(0x965480, self); }
}
}
