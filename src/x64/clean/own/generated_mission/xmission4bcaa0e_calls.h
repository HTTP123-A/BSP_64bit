// xmission4bcaa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission4bcaa0e_types.h"

namespace game::xmission4bcaa0e {
constexpr u32 kFunction_StorageOperation_EmptyContinuation = game::exe::fn::session::nothingToDo;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline s32& g_E188C4 = global<s32>(game::exe::var::data::data_E188C4);
inline Ref<Object_11>& g_E18D80 = global<Ref<Object_11>>(game::exe::var::data::data_E18D80);
inline Ref<Object_10>& g_E18E6C = global<Ref<Object_10>>(game::exe::var::data::promptScreen);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
inline Ref<Object_18>& g_F87198 = global<Ref<Object_18>>(game::exe::var::data::data_F87198);
inline Ref<Object_12>& g_F89B34 = global<Ref<Object_12>>(game::exe::var::data::soundRequestsSlot);
inline Ref<Object_3>& g_F8A2FC = global<Ref<Object_3>>(game::exe::var::networkSession);
namespace exe {
inline s32 SingletonLifetime_Unregister(Word self, Word a1) { return callVia<s32>(k3_00BCFCA0, game::exe::fn::shared::forgetSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004BEB60, game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, self, {a1, a2, a3, a4}); }
inline s32 InGameHud_GetControlledUnit() { return callVia<s32>(k3_00644230, game::exe::fn::hud::BSP_InGameHud_GetControlledUnit, 0); }
inline bool Unit_IsSelectableForControl(Word self, Word edx_, Word a1) { return callRegistersVia<bool>(k3_00645060, game::exe::fn::entity::isSelectable, self, edx_, {a1}); }
inline bool Unit_IsSelectableForCurrentPlayer(Word self, Word edx_) { return callRegistersVia<bool>(k3_00645160, game::exe::fn::unit::isSelectableForCurrentPlayer, self, edx_); }
inline s32 InGameHudRoot_SetSpectatedUnit(Word self, Word a1) { return callVia<s32>(k3_00647300, game::exe::fn::unit::show, self, {a1}); }
inline s32 InGameHudRoot_EnsureSelectableControlledUnit(Word self) { return callVia<s32>(k3_00648930, game::exe::fn::hud::BSP_InGameHudRoot_EnsureSelectableControlledUnit, self); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline bool HudSupportManagerScreen_IsMode1(Word self) { return callVia<bool>(k3_006529F0, game::exe::fn::hud::BSP_HudSupportManagerScreen_IsMode1, self); }
inline s32 PlayerProfile_SaveThenCall(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FA1B0, game::exe::fn::playerProfile::saveThenCall, self, {a1, a2}); }
}
}
