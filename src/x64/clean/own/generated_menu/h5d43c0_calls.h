#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d43c0_types.h"

namespace game::h5d43c0 {
constexpr u32 kFunction_PromptResult_LeaveMultiMenu = game::exe::fn::hud::BSP_PromptResult_LeaveMultiMenu;
constexpr u32 kFunction_PromptResult_SetQuitFlag = game::exe::fn::other::BSP_PromptResult_SetQuitFlag;
constexpr u32 kFunction_PromptResult_Surrender = game::exe::fn::render::BSP_PromptResult_Surrender;
constexpr u32 kText_globals_areyousureexit = game::exe::var::rdata::rdata_CF1DF4;   // "|.\n|globals.areyousureexit"
constexpr u32 kText_globals_areyousurequit = game::exe::var::text::globals_areyousurequit;   // "globals.areyousurequit"
constexpr u32 kText_globals_exitprogram = game::exe::var::rdata::rdata_CF1E28;   // "globals.exitprogram|.\n|"
constexpr u32 kText_globals_quit = game::exe::var::rdata::rdata_CF1E58;   // "globals.quit|.\n|"
constexpr u32 kText_globals_willendsession = game::exe::var::text::globals_willendsession;   // "globals.willendsession"
constexpr u32 kText_globals_willendsession_ = game::exe::var::rdata::rdata_CE7B80;   // "globals.willendsession|.\n|"
constexpr u32 kText_ingame_pause_surrender_yesno = game::exe::var::text::ingame_pause_surrender_yesno;   // "ingame.pause_surrender_yesno"
inline Ref<u8>& g_E0889C = global<Ref<u8>>(game::exe::var::data::entryTexts);
inline s32& g_E088A0 = global<s32>(game::exe::var::data::data_E088A0);
inline s32& g_E088A4 = global<s32>(game::exe::var::data::data_E088A4);
inline s32& g_E088A8 = global<s32>(game::exe::var::data::data_E088A8);
inline s32& g_E088AC = global<s32>(game::exe::var::data::data_E088AC);
inline s32& g_E088B0 = global<s32>(game::exe::var::data::data_E088B0);
inline s32& g_E088B4 = global<s32>(game::exe::var::data::data_E088B4);
inline s32& g_E088B8 = global<s32>(game::exe::var::data::data_E088B8);
inline s32& g_E088BC = global<s32>(game::exe::var::data::data_E088BC);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline u8& g_E19549 = global<u8>(game::exe::var::data::data_E19549);
inline u8& g_E1954A = global<u8>(game::exe::var::data::data_E1954A);
inline s32& g_E19550 = global<s32>(game::exe::var::pause::networkRow);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline Ref<Object_12>& g_E198B8 = global<Ref<Object_12>>(game::exe::var::menus::options);
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(game::exe::var::view);
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline bool Game_SessionLocalSideCheck(Word self) { return callVia<bool>(k3_004BB8A0, game::exe::fn::network::BSP_Game_SessionLocalSideCheck, self); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, game::exe::fn::hud::BSP_Game_TogglePauseMenu, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 HudPauseMultiScreen_BuildMenuRows(Word self, Word edx_) { return callRegistersVia<s32>(k3_005D39A0, game::exe::fn::hud::BSP_HudPauseMultiScreen_BuildMenuRows, self, edx_); }
inline s32 HudPauseScreen_ShowPage(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FD890, game::exe::fn::hud::closeScreenD8, self, {a1, a2}); }
inline s32 HudPauseScreen_BuildHintList(Word self) { return callVia<s32>(k3_00601200, game::exe::fn::hud::BSP_HudPauseScreen_BuildHintList, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, game::exe::fn::menu::pushNetworkScreen, self, {a1}); }
inline s32 Session_RequestPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771F20, game::exe::fn::render::BSP_Session_RequestPlayerSurrender, self, {a1, a2}); }
}
}
