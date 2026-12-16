// xmission4bcaa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4bcaa0e_types.h"

namespace game::xmission4bcaa0e {
constexpr u32 kFunction_StorageOperation_EmptyContinuation = 0xBD53C0;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline s32& g_E188C4 = global<s32>(0xE188C4);
inline Ref<Object_11>& g_E18D80 = global<Ref<Object_11>>(0xE18D80);
inline Ref<Object_10>& g_E18E6C = global<Ref<Object_10>>(0xE18E6C);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(0xE198C4);
inline Ref<Object_18>& g_F87198 = global<Ref<Object_18>>(0xF87198);
inline Ref<Object_12>& g_F89B34 = global<Ref<Object_12>>(0xF89B34);
inline Ref<Object_3>& g_F8A2FC = global<Ref<Object_3>>(0xF8A2FC);
namespace exe {
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, 0xBCFCA0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4BEB60, self, {a1, a2, a3, a4}); }
inline s32 InGameHud_GetControlledUnit() { return call<s32>(0x644230, 0); }
inline bool Unit_IsSelectableForControl(Word self, Word edx_, Word a1) { return callRegisters<bool>(0x645060, self, edx_, {a1}); }
inline bool Unit_IsSelectableForCurrentPlayer(Word self, Word edx_) { return callRegistersVia<bool>(k3_00645160, 0x645160, self, edx_); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, 0x647300, self, {a1}); }
inline s32 InGameHudRoot_EnsureSelectableControlledUnit(Word self) { return call<s32>(0x648930, self); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, 0x6529E0, self); }
inline bool HudSupportManagerScreen_IsMode1(Word self) { return call<bool>(0x6529F0, self); }
inline s32 PlayerProfile_SaveThenCall(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FA1B0, 0x7FA1B0, self, {a1, a2}); }
}
}
