#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d3f20_types.h"

namespace game::h5d3f20 {
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19550 = global<s32>(game::exe::var::pause::networkRow);
inline Ref<Object_2>& g_E198C4 = global<Ref<Object_2>>(game::exe::var::view);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_10* MenuPromptScreen_GetSingleton(Word self) { return callVia<Object_10*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline u8 AutoTest_Step(Word self, Word a1) { return callVia<u8>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline s32 function_4B7DE0(Word self) { return callVia<s32>(k3_004B7DE0, game::exe::fn::other::fn_4B7DE0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline Object_8* PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<Object_8*>(k3_004D48A0, game::exe::fn::other::BSP_PooledStringList_CopyConstruct, self, {a1}); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, game::exe::fn::hud::BSP_Game_TogglePauseMenu, self); }
inline Object_5* AwardTracker_GetSingleton(Word self) { return callVia<Object_5*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 HudPauseScreen_ShowPage(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FD890, game::exe::fn::hud::closeScreenD8, self, {a1, a2}); }
inline s32 HudPauseScreen_UpdateHints(Word self) { return callVia<s32>(k3_006037D0, game::exe::fn::hud::BSP_HudPauseScreen_UpdateHints, self); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
}
}
