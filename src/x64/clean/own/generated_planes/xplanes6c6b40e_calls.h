// xplanes6c6b40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6c6b40e_types.h"

namespace game::xplanes6c6b40e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_AirOps = game::exe::vtable::SquadronWatcher;   // table of functions
constexpr u32 kTable_AirOpsBlock = game::exe::var::rdata::rdata_CF88A0;   // table of functions
constexpr u32 kTable_AirOpsBlock_ = game::exe::var::rdata::rdata_CF868C;   // table of functions
constexpr u32 kTable_AirOpsCallbackList8888 = game::exe::var::rdata::rdata_CF8888;   // table of functions
constexpr u32 kTable_CG = game::exe::vtable::NoOwner;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_4870F0() { return callVia<s32>(k3_004870F0, game::exe::fn::other::makeRowListHead, 0); }
inline s32 function_659350() { return callVia<s32>(k3_00659350, game::exe::fn::other::fn_659350, 0); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 STL_List_BuyHeadNode() { return callVia<s32>(k3_006BFA20, game::exe::fn::other::STL_List_BuyHeadNode_006bfa20, 0); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_006BFB90, game::exe::fn::other::STL_List_Clear_006bfb90, self); }
inline Object_17* function_6BFD60() { return callVia<Object_17*>(k3_006BFD60, game::exe::fn::other::fn_6BFD60, 0); }
inline s32 STL_List_Clear_6C1430(Word self) { return callVia<s32>(k3_006C1430, game::exe::fn::other::STL_List_Clear_006c1430, self); }
inline s32 AirOpsSquadronKillObserver_OnNotify(Word self, Word a1) { return callVia<s32>(k3_006C4B30, game::exe::fn::ai::BSP_AirOpsSquadronKillObserver_OnNotify, self, {a1}); }
inline s32 AirOpsCallbackList_Construct(Word self) { return callVia<s32>(k3_006C4FA0, game::exe::fn::other::BSP_AirOpsCallbackList_Construct, self); }
inline s32 function_6C6BB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006C6BB0, game::exe::fn::planes::fn_6C6BB0, self, {a1, a2, a3, a4, a5}); }
inline u32 function_6C6C10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_006C6C10, game::exe::fn::planes::fn_6C6C10, self, {a1, a2, a3, a4, a5}); }
inline s32 AirOpsCallbackList8888_OnNotify(Word self, Word a1) { return callVia<s32>(k3_006C88D0, game::exe::fn::other::BSP_AirOpsCallbackList8888_OnNotify, self, {a1}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006C97B0, game::exe::fn::other::STL_Vector_InsertN_006c97b0, self, {a1, a2, a3, a4}); }
inline u32 STL_Vector_InsertN_6C9A50(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_006C9A50, game::exe::fn::other::STL_Vector_InsertN_006c9a50, self, {a1, a2, a3, a4}); }
inline s32 function_6CA010(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006CA010, game::exe::fn::planes::fn_6CA010, self, {a1, a2, a3, a4}); }
inline u32 function_6CA0F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<u32>(k3_006CA0F0, game::exe::fn::planes::fn_6CA0F0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 VehicleClass_GetRegistryId(Word self) { return callVia<s32>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
}
