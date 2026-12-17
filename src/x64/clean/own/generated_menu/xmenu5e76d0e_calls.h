// xmenu5e76d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5e76d0e_types.h"

namespace game::xmenu5e76d0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_MultiModeSelectorScreen = game::exe::var::rdata::rdata_CF2B44;   // table of functions
constexpr u32 kTable_MultiModeSelectorScreen_ = game::exe::var::rdata::rdata_CF2B30;   // table of functions
constexpr u32 kTable_MultiModeSelectorScreen__ = game::exe::var::rdata::rdata_CF2B10;   // table of functions
constexpr u32 kText_FE_main_skirmish_title = game::exe::var::text::FE_main_skirmish_title;   // "FE.main_skirmish_title"
constexpr u32 kText_FE_pc_xsm_requireslive = game::exe::var::text::FE_pc_xsm_requireslive;   // "FE_pc.xsm_requireslive"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_connection_t_Text = game::exe::var::text::connection_t_Text;   // "connection_t_Text"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_globals_multimodeselector_title = game::exe::var::text::globals_multimodeselector_title;   // "globals.multimodeselector_title"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_newplayer = game::exe::var::text::globals_newplayer;   // "globals.newplayer"
constexpr u32 kText_globals_select = game::exe::var::text::globals_select;   // "globals.select"
constexpr u32 kText_server_name_t_Text = game::exe::var::text::server_name_t_Text;   // "server_name_t_Text"
inline u8& g_E08700 = global<u8>(game::exe::var::data::data_E08700);
inline s32* const table_E0898C = &global<s32>(game::exe::var::data::data_E0898C);
inline Ref<Object_7>* const table_E089A4 = &global<Ref<Object_7>>(game::exe::var::data::data_E089A4);
inline s32* const table_E089BC = &global<s32>(game::exe::var::data::data_E089BC);
inline Ref<Object_7>* const table_E08E00 = &global<Ref<Object_7>>(game::exe::var::data::data_E08E00);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E19610 = global<s32>(game::exe::var::menu::modeResetValue);
inline s32& g_E19614 = global<s32>(game::exe::var::menu::modeResetValue2);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_33>& g_E198AC = global<Ref<Object_33>>(game::exe::var::menus::main);
inline Ref<MenuManager>& g_E198B4 = global<Ref<MenuManager>>(game::exe::var::menus::network);
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
inline Ref<Object_31>& g_F8A2FC = global<Ref<Object_31>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline bool XenonSystemManager_GetCommunicationPrivilege(Word self, Word a1) { return callVia<bool>(k3_00A3EB30, game::exe::fn::other::BSP_XenonSystemManager_GetCommunicationPrivilege, self, {a1}); }
inline s32 function_A4D452(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D452, game::exe::fn::network::fn_A4D452, 0, {a1, a2, a3}); }
inline s32 function_A4D458(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D458, game::exe::fn::network::fn_A4D458, 0, {a1, a2, a3}); }
inline s32 function_A4D45E(Word a1) { return callVia<s32>(k3_00A4D45E, game::exe::fn::network::fn_A4D45E, 0, {a1}); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectFirstSelectable(Word self) { return callVia<s32>(k3_00A9C310, game::exe::fn::menu::firstUsableRow, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_29* GuiWidget_GetSize(Word self) { return callVia<Object_29*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Object_20* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_20*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline Object_19* GuiWidget_GetLocalPosition(Word self) { return callVia<Object_19*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetListenerFields(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA6BC0, game::exe::fn::menu::setListener, self, {a1, a2}); }
inline s32 GuiWidget_SetLocalZ(Word self, Word a1) { return callVia<s32>(k3_00AA7910, game::exe::fn::hud::BSP_GuiWidget_SetLocalZ, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline AwardRecord* NativeString_FromInt(Word self, Word a1) { return callVia<AwardRecord*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline float HudDigitGauge_RoundValue(Word a1) { return callFloatVia(k3_004396F0, game::exe::fn::hud::BSP_HudDigitGauge_RoundValue, 0, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline Object_22* SoundRequestQueue_GetSingleton(Word self) { return callVia<Object_22*>(k3_004C1B90, game::exe::fn::sound::requests, self); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 GuiWidget_SetUniformScale(Word self, Word a1) { return callVia<s32>(k3_004FB9E0, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, self, {a1}); }
inline Object_17* AwardRecord_DestroyActualStorage(Word self) { return callVia<Object_17*>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 AwardRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0050A210, game::exe::fn::other::BSP_AwardRecord_CopyConstruct, self, {a1}); }
inline s32 AwardTable_FindRecord(Word self, Word a1) { return callVia<s32>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
inline s32 FrontEndFrame_SetFlag(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::app::BSP_FrontEndFrame_SetFlag, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 SessionBrowserRow_SetConnectionIcons(Word self, Word edx_) { return callRegistersVia<s32>(k3_00578320, game::exe::fn::hud::BSP_SessionBrowserRow_SetConnectionIcons, self, edx_); }
inline s32 MultiModeSelector_SetMode(Word self) { return callVia<s32>(k3_005D5660, game::exe::fn::other::BSP_MultiModeSelector_SetMode, self); }
inline Object_17* MultiMainMenu_RefreshOnlineState(Word self, Word ebx_) { return callWith<Object_17*>(game::exe::fn::hud::BSP_MultiMainMenu_RefreshOnlineState, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MultiMainMenuScreen_UpdateSessionList(Word self) { return callVia<s32>(k3_005E9BE0, game::exe::fn::hud::BSP_MultiMainMenuScreen_UpdateSessionList, self); }
inline s32 MultiModeSelectorScreen_RefreshServerInfo(Word self) { return callVia<s32>(k3_005EBDD0, game::exe::fn::other::BSP_MultiModeSelectorScreen_RefreshServerInfo, self); }
inline s32 MultiModeSelectorScreen_RefreshMapList(Word self) { return callVia<s32>(k3_005EC250, game::exe::fn::other::BSP_MultiModeSelectorScreen_RefreshMapList, self); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_EndThumbDrag(Word self) { return callVia<s32>(k3_00683320, game::exe::fn::hud::BSP_GuiScroller_EndThumbDrag, self); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_ScrollTowardStart(Word self, Word a1) { return callVia<s32>(k3_00683680, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardStart, self, {a1}); }
inline s32 GuiScroller_ScrollTowardEnd(Word self, Word a1) { return callVia<s32>(k3_00683700, game::exe::fn::hud::BSP_GuiScroller_ScrollTowardEnd, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
inline s32 GuiScroller_Update(Word self, Word a1) { return callVia<s32>(k3_00683820, game::exe::fn::hud::BSP_GuiScroller_Update, self, {a1}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline bool MenuManager_HasScreen(Word self, Word a1, Word a2) { return callVia<bool>(k3_00687860, game::exe::fn::hud::BSP_MenuManager_HasScreen, self, {a1, a2}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline s32 PlayerProfile_SetDisplayName(Word self, Word a1) { return callVia<s32>(k3_007F9340, game::exe::fn::files::BSP_PlayerProfile_SetDisplayName, self, {a1}); }
}
}
