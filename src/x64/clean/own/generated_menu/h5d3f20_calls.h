#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d3f20_types.h"

namespace game::h5d3f20 {
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_globals_navigate = 0xCEB394;   // "globals.navigate"
constexpr u32 kText_globals_select = 0xCEB3EC;   // "globals.select"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E19550 = global<s32>(0xE19550);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(0xE198C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_10* MenuPromptScreen_GetSingleton(Word self) { return call<Object_10*>(0x425D10, self); }
inline u8 AutoTest_Step(Word self, Word a1) { return call<u8>(0x427190, self, {a1}); }
inline s32 function_4B7DE0(Word self) { return call<s32>(0x4B7DE0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline Object_8* PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<Object_8*>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, 0x4DB030, self); }
inline Object_5* AwardTracker_GetSingleton(Word self) { return call<Object_5*>(0x4E1CA0, self); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 HudPauseScreen_ShowPage(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FD890, 0x5FD890, self, {a1, a2}); }
inline s32 HudPauseScreen_UpdateHints(Word self) { return call<s32>(0x6037D0, self); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, 0x683820, self, {a1}); }
}
}
