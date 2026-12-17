// xshared7b3300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7b3300e_types.h"

namespace game::xshared7b3300e {
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05840;   // table of functions
constexpr u32 kTable_NetPath = game::exe::var::rdata::rdata_D054B4;   // table of functions
constexpr u32 kTable_NetPath_ = game::exe::var::rdata::rdata_D054AC;   // table of functions
constexpr u32 kTable_NetPath__ = game::exe::var::rdata::rdata_D054A8;   // table of functions
constexpr u32 kTable_NetPath___ = game::exe::var::rdata::rdata_D054A0;   // table of functions
constexpr u32 kTable_NetPath____ = game::exe::var::rdata::rdata_D0546C;   // table of functions
constexpr u32 kTable_PilotPlanElement = game::exe::var::rdata::rdata_D056E8;   // table of functions
constexpr u32 kText_P4 = game::exe::var::rdata::rdata_D054D0;   // "P4{"
constexpr u32 kText_x = game::exe::var::scene::textX;   // " "{"
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 Point3Array_SetAtDirty(Word self, Word a1, Word a2) { return callVia<s32>(k3_00480860, game::exe::fn::other::BSP_Point3Array_SetAtDirty, self, {a1, a2}); }
inline s32 function_480890(Word self, Word a1) { return callVia<s32>(k3_00480890, game::exe::fn::scene::fn_480890, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 PathOwner_SaveEntityAndPoints(Word self, Word a1) { return callVia<s32>(k3_007B0BA0, game::exe::fn::other::BSP_PathOwner_SaveEntityAndPoints_0077c160, self, {a1}); }
inline s32 Point3PtrArray_Destruct(Word self) { return callVia<s32>(k3_007B1A80, game::exe::fn::point3PtrArray::destruct, self); }
inline s32 Point3PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_007B1B40, game::exe::fn::other::BSP_Point3PtrArray_EraseAt, self, {a1}); }
inline s32 Point3PtrArray_InsertAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_007B2850, game::exe::fn::other::BSP_Point3PtrArray_InsertAt, self, {a1, a2}); }
inline s32 function_7B3190(Word self, Word a1) { return callVia<s32>(k3_007B3190, game::exe::fn::other::fn_7B3190, self, {a1}); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_LandSharedState_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
