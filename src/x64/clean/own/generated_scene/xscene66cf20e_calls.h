// xscene66cf20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene66cf20e_types.h"

namespace game::xscene66cf20e {
constexpr u32 kFunction_ObserverEndpoint_InvokeCallbackSlot04 = 0x693550;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CG = 0xCF7E64;   // table of functions
constexpr u32 kTable_ObserverLockOwner = 0xCF7E70;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_20>& g_E198E4 = global<Ref<Object_20>>(0xE198E4);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline bool function_653E80(Word self, Word a1) { return call<bool>(0x653E80, self, {a1}); }
inline bool function_653F60(Word self, Word a1) { return call<bool>(0x653F60, self, {a1}); }
inline s32 function_654F20(Word self) { return call<s32>(0x654F20, self); }
inline s32 function_655310(Word self) { return call<s32>(0x655310, self); }
inline s32 function_655450(Word self) { return call<s32>(0x655450, self); }
inline s32 function_6582D0(Word self) { return call<s32>(0x6582D0, self); }
inline Object_5* function_66B030(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_5*>(0x66B030, self, {a1, a2, a3, a4}); }
inline Object_8* function_66CD30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_8*>(0x66CD30, self, {a1, a2, a3, a4}); }
inline Object_2* function_66CF20(Word self, Word a1, Word a2) { return callVia<Object_2*>(k3_0066CF20, 0x66CF20, self, {a1, a2}); }
inline Object_6* function_66D820(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_0066D820, 0x66D820, self, {a1, a2}); }
inline s32 STL_TreeIterator_Increment(Word self) { return call<s32>(0x683D10, self); }
inline Object_18* ObserverLockOwner_Get(Word self) { return call<Object_18*>(0x694280, self); }
inline s32 STL_remove_observer_edge_ptr(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x694D30, self, edx_, {a1}); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x695BC0, self, {a1, a2, a3, a4}); }
inline s32 function_695D00(Word self, Word a1, Word a2) { return call<s32>(0x695D00, self, {a1, a2}); }
inline s32 ObserverEdges_DispatchSchedule(Word self, Word edx_) { return callRegisters<s32>(0x695F90, self, edx_); }
}
}
