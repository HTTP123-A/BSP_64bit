// xplanes6c6b40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6c6b40e_types.h"

namespace game::xplanes6c6b40e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_AirOps = 0xCF6514;   // table of functions
constexpr u32 kTable_AirOpsBlock = 0xCF88A0;   // table of functions
constexpr u32 kTable_AirOpsBlock_ = 0xCF868C;   // table of functions
constexpr u32 kTable_AirOpsCallbackList8888 = 0xCF8888;   // table of functions
constexpr u32 kTable_CG = 0xCF88F8;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_4870F0() { return call<s32>(0x4870F0, 0); }
inline s32 function_659350() { return call<s32>(0x659350, 0); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 STL_List_BuyHeadNode() { return call<s32>(0x6BFA20, 0); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x6BFB90, self); }
inline Object_17* function_6BFD60() { return call<Object_17*>(0x6BFD60, 0); }
inline s32 STL_List_Clear_6C1430(Word self) { return call<s32>(0x6C1430, self); }
inline s32 AirOpsSquadronKillObserver_OnNotify(Word self, Word a1) { return callVia<s32>(k3_006C4B30, 0x6C4B30, self, {a1}); }
inline s32 AirOpsCallbackList_Construct(Word self) { return callVia<s32>(k3_006C4FA0, 0x6C4FA0, self); }
inline s32 function_6C6BB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6C6BB0, self, {a1, a2, a3, a4, a5}); }
inline u32 function_6C6C10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<u32>(0x6C6C10, self, {a1, a2, a3, a4, a5}); }
inline s32 AirOpsCallbackList8888_OnNotify(Word self, Word a1) { return call<s32>(0x6C88D0, self, {a1}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x6C97B0, self, {a1, a2, a3, a4}); }
inline u32 STL_Vector_InsertN_6C9A50(Word self, Word a1, Word a2, Word a3, Word a4) { return call<u32>(0x6C9A50, self, {a1, a2, a3, a4}); }
inline s32 function_6CA010(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006CA010, 0x6CA010, self, {a1, a2, a3, a4}); }
inline u32 function_6CA0F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<u32>(k3_006CA0F0, 0x6CA0F0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 VehicleClass_GetRegistryId(Word self) { return call<s32>(0x95B9C0, self); }
}
}
