// xmenu5efba0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5efba0e_types.h"

namespace game::xmenu5efba0e {
constexpr u32 kFunction_PromptResult_ApplyAndSaveSettings = game::exe::fn::other::BSP_PromptResult_ApplyAndSaveSettings;
constexpr u32 kFunction_StorageOperation_EmptyContinuation = game::exe::fn::session::nothingToDo;
constexpr u32 kText_FE_layout = game::exe::var::text::FE_layout;   // "FE.layout"
constexpr u32 kText_FE_opt_damagedcontent = game::exe::var::text::FE_opt_damagedcontent;   // "FE.opt_damagedcontent"
constexpr u32 kText_FE_opt_newcontent = game::exe::var::text::FE_opt_newcontent;   // "FE.opt_newcontent"
constexpr u32 kText_FE_opt_restart = game::exe::var::text::FE_opt_restart;   // "FE.opt_restart"
constexpr u32 kText_FE_options = game::exe::var::text::FE_options;   // "FE_options"
constexpr u32 kText_FE_xbox_xsm_saveconfirm = game::exe::var::text::FE_xbox_xsm_saveconfirm;   // "FE_xbox.xsm_saveconfirm"
constexpr u32 kText_Options = game::exe::var::text::Options;   // "_Options"
constexpr u32 kText_arrow_left_Icon = game::exe::var::text::arrow_left_Icon;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = game::exe::var::text::arrow_right_Icon;   // "arrow_right_Icon"
constexpr u32 kText_d = game::exe::var::rdata::rdata_CE3A34;   // "%d"
constexpr u32 kText_dodgeListboxAutoControl_Group = game::exe::var::text::dodgeListboxAutoControl_Group;   // "dodgeListboxAutoControl_Group"
constexpr u32 kText_globals_accept = game::exe::var::text::globals_accept;   // "globals.accept"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_cancel = game::exe::var::text::globals_cancel;   // "globals.cancel"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_default = game::exe::var::text::globals_default;   // "globals.default"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_u = game::exe::var::rdata::rdata_CF393C;   // "%u"
constexpr u32 kText_var_Text = game::exe::var::text::var_Text;   // "var_Text"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<Object_9>& g_E19698 = global<Ref<Object_9>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_14>& g_E198B4 = global<Ref<Object_14>>(game::exe::var::menus::network);
inline Ref<Object_10>& g_E198C4 = global<Ref<Object_10>>(game::exe::var::view);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<OptionsScreen>& g_F8ABE8 = global<Ref<OptionsScreen>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 function_A4C2D0(Word a1) { return callVia<s32>(k3_00A4C2D0, game::exe::fn::menu::soundAnswerCall, 0, {a1}); }
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4C1710(Word self) { return callVia<s32>(k3_004C1710, game::exe::fn::menu::soundAnswerCall2, self); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::menu::applySettings, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Settings_SaveToProfile(Word a1) { return callVia<s32>(k3_008D6C00, game::exe::fn::settings::save, 0, {a1}); }
}
}
