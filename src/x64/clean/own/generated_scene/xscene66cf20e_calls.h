// xscene66cf20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene66cf20e_types.h"

namespace game::xscene66cf20e {
constexpr u32 kFunction_ObserverEndpoint_InvokeCallbackSlot04 = game::exe::fn::other::BSP_ObserverEndpoint_InvokeCallbackSlot04;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CF7E64;   // table of functions
constexpr u32 kTable_ObserverLockOwner = game::exe::var::rdata::rdata_CF7E70;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_20>& g_E198E4 = global<Ref<Object_20>>(game::exe::var::shared::telling);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool function_653E80(Word self, Word a1) { return callVia<bool>(k3_00653E80, game::exe::fn::other::fn_653E80, self, {a1}); }
inline bool function_653F60(Word self, Word a1) { return callVia<bool>(k3_00653F60, game::exe::fn::other::fn_653F60, self, {a1}); }
inline s32 function_654F20(Word self) { return callVia<s32>(k3_00654F20, game::exe::fn::other::fn_654F20, self); }
inline s32 function_655310(Word self) { return callVia<s32>(k3_00655310, game::exe::fn::other::fn_655310, self); }
inline s32 function_655450(Word self) { return callVia<s32>(k3_00655450, game::exe::fn::other::fn_655450, self); }
inline s32 function_6582D0(Word self) { return callVia<s32>(k3_006582D0, game::exe::fn::other::fn_6582D0, self); }
inline Object_5* function_66B030(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_0066B030, game::exe::fn::other::fn_66B030, self, {a1, a2, a3, a4}); }
inline Object_8* function_66CD30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_0066CD30, game::exe::fn::other::fn_66CD30, self, {a1, a2, a3, a4}); }
inline Object_2* function_66CF20(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_0066CF20, game::exe::fn::scene::fn_66CF20, self, {a1, a2}); }
inline Object_6* function_66D820(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_0066D820, game::exe::fn::scene::fn_66D820, self, {a1, a2}); }
inline s32 STL_TreeIterator_Increment(Word self) { return callVia<s32>(k3_00683D10, game::exe::fn::other::STL_TreeIterator_Increment, self); }
inline Object_18* ObserverLockOwner_Get(Word self) { return callVia<Object_18*>(k3_00694280, game::exe::fn::shared::lockOfLinks, self); }
inline s32 STL_remove_observer_edge_ptr(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00694D30, game::exe::fn::other::STL_remove_observer_edge_ptr_00694d30, self, edx_, {a1}); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00695BC0, game::exe::fn::other::STL_inst_00695bc0, self, {a1, a2, a3, a4}); }
inline s32 function_695D00(Word self, Word a1, Word a2) { return callVia<s32>(k3_00695D00, game::exe::fn::other::fn_695D00, self, {a1, a2}); }
inline s32 ObserverEdges_DispatchSchedule(Word self, Word edx_) { return callRegistersVia<s32>(k3_00695F90, game::exe::fn::other::BSP_ObserverEdges_DispatchSchedule, self, edx_); }
}
}
