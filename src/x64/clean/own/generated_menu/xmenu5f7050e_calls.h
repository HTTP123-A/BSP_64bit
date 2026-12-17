// xmenu5f7050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f7050e_types.h"

namespace game::xmenu5f7050e {
constexpr u32 kFunction_5EF4F0 = game::exe::fn::menu::fn_5EF4F0;
constexpr u32 kFunction_PromptResult_OptionsApply = game::exe::fn::other::BSP_PromptResult_OptionsApply_005f6fb0;
constexpr u32 kFunction_PromptResult_OptionsDefaults = game::exe::fn::other::BSP_PromptResult_OptionsDefaults_005efcb0;
constexpr u32 kFunction_PromptResult_OptionsDefaults_ = game::exe::fn::other::BSP_PromptResult_OptionsDefaults_005efcd0;
constexpr u32 kFunction_PromptResult_VideoConfirm = game::exe::fn::other::BSP_PromptResult_VideoConfirm;
constexpr u32 kText_FE_clantag_verto = game::exe::var::text::FE_clantag_verto;   // "FE.clantag_verto"
constexpr u32 kText_FE_opt_vid_res_confirm = game::exe::var::text::FE_opt_vid_res_confirm;   // "FE.opt_vid_res_confirm"
constexpr u32 kText_FE_xbox_xsm_dlcchanged = game::exe::var::text::FE_xbox_xsm_dlcchanged;   // "FE_xbox.xsm_dlcchanged"
constexpr u32 kText_FE_xbox_xsm_saveconfirm = game::exe::var::text::FE_xbox_xsm_saveconfirm;   // "FE_xbox.xsm_saveconfirm"
constexpr u32 kText_ResolutionRevertTimer = game::exe::var::text::ResolutionRevertTimer;   // "ResolutionRevertTimer"
constexpr u32 kText_arrow_left_Icon = game::exe::var::text::arrow_left_Icon;   // "arrow_left_Icon"
constexpr u32 kText_attackmove = game::exe::var::strings::attackMove;   // "attackmove"
constexpr u32 kText_fe_clantag_chars = game::exe::var::text::fe_clantag_chars;   // "fe.clantag_chars"
constexpr u32 kText_fe_clantag_filter = game::exe::var::text::fe_clantag_filter;   // "fe.clantag_filter"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<PlaneSquadron>& g_E188D8 = global<Ref<PlaneSquadron>>(game::exe::var::playerObject);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<FrontEndScreen>& g_E19698 = global<Ref<FrontEndScreen>>(game::exe::var::menu::pleaseWait);
inline Ref<Object_8>& g_E198AC = global<Ref<Object_8>>(game::exe::var::menus::main);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(game::exe::var::menus::options);
inline Ref<Object_27>& g_E198C4 = global<Ref<Object_27>>(game::exe::var::view);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline s32& g_F88984 = global<s32>(game::exe::var::data::data_F88984);
inline u8& g_F8899E = global<u8>(game::exe::var::menu::fullScreen);
inline s32& g_F889F8 = global<s32>(game::exe::var::menu::revertVideoValue);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline float& g_F88C28 = global<float>(game::exe::var::data::data_F88C28);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline s32& g_F8D394 = global<s32>(game::exe::var::mission::renderer);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 function_A4D416(Word a1) { return callVia<s32>(k3_00A4D416, game::exe::fn::network::fn_A4D416, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 function_A4D46A(Word a1) { return callVia<s32>(k3_00A4D46A, game::exe::fn::menu::revertVideoCall, 0, {a1}); }
inline s32 SoundStream_SetGain(Word self, Word a1) { return callVia<s32>(k3_00A864F0, game::exe::fn::files::BSP_SoundStream_SetGain, self, {a1}); }
inline s32 SoundStream_Update(Word self, Word a1) { return callVia<s32>(k3_00A874D0, game::exe::fn::files::BSP_SoundStream_Update, self, {a1}); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return callVia<s32>(k3_00A9C740, game::exe::fn::hud::BSP_GuiListbox_SelectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return callVia<s32>(k3_00A9C990, game::exe::fn::listbox::rowData, self); }
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<s32>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline FrontEnd* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<FrontEnd*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline s32 FrontEndScreen_MarkVisibleAndRefresh(Word self) { return callVia<s32>(k3_004B6E30, game::exe::fn::other::BSP_FrontEndScreen_MarkVisibleAndRefresh, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<u8>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 ControlLayoutScreen_SetPayload(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00527C80, game::exe::fn::weapons::BSP_ControlLayoutScreen_SetPayload, self, {a1, a2, a3, a4}); }
inline s32 NativeString_ConstructByte(Word self, Word a1) { return callVia<s32>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline bool MainMenu_CheckAccountGate(Word self) { return callVia<bool>(k3_00585810, game::exe::fn::hud::BSP_MainMenu_CheckAccountGate, self); }
inline bool MainMenu_CheckConnectionGate(Word ebx_) { return callWith<bool>(game::exe::fn::hud::BSP_MainMenu_CheckConnectionGate, {{&Cpu::ebx, ebx_}}, {}); }
inline s32 function_59BEB0(Word self) { return callVia<s32>(k3_0059BEB0, game::exe::fn::menu::fn_59BEB0, self); }
inline bool Utf16Char_SanitizeForName(Word a1) { return callVia<bool>(k3_005EF500, game::exe::fn::other::BSP_Utf16Char_SanitizeForName, 0, {a1}); }
inline s32 OptionsScreen_ResetLanguageState(Word self) { return callVia<s32>(k3_005EF550, game::exe::fn::other::BSP_OptionsScreen_ResetLanguageState, self); }
inline s32 OptionsScreen_ResetToDefaults(Word self) { return callVia<s32>(k3_005EFAB0, game::exe::fn::optionsScreen::resetToDefaults, self); }
inline s32 OptionsScreen_LeaveToMainMenu(Word self) { return callVia<s32>(k3_005F0A80, game::exe::fn::hud::BSP_OptionsScreen_LeaveToMainMenu, self); }
inline s32 OptionsScreen_RefreshContentRows(Word self) { return callVia<s32>(k3_005F2D20, game::exe::fn::other::BSP_OptionsScreen_RefreshContentRows, self); }
inline s32 OptionsScreen_RefreshVideoRows(Word self) { return callVia<s32>(k3_005F2F20, game::exe::fn::other::BSP_OptionsScreen_RefreshVideoRows, self); }
inline s32 OptionsScreen_RefreshControlRows(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_RefreshControlRows, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_BuildContentPage(Word self) { return callVia<s32>(k3_005F3B50, game::exe::fn::other::BSP_OptionsScreen_BuildContentPage, self); }
inline s32 OptionsScreen_BuildControlPage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_BuildControlPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_BuildVideoPage(Word self, Word edi_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_BuildVideoPage, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 OptionsScreen_AdjustFocusedValue(Word self, Word a1) { return callVia<s32>(k3_005F42D0, game::exe::fn::other::BSP_OptionsScreen_AdjustFocusedValue, self, {a1}); }
inline s32 OptionsScreen_RefreshGameRows(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_RefreshGameRows, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_RefreshAudioRows(Word self) { return callVia<s32>(k3_005F4FA0, game::exe::fn::sound::BSP_OptionsScreen_RefreshAudioRows, self); }
inline s32 OptionsScreen_BuildGamePage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_BuildGamePage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsScreen_BuildAudioPage(Word self) { return callVia<s32>(k3_005F59F0, game::exe::fn::sound::BSP_OptionsScreen_BuildAudioPage, self); }
inline s32 OptionsScreen_ReturnToList(Word self, Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_ReturnToList, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 OptionsScreen_CommitSettings(Word self) { return callVia<s32>(k3_005F65C0, game::exe::fn::optionsScreen::commitSettings, self); }
inline s32 OptionsScreen_ConfirmChanges(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_ConfirmChanges, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool Unit_DirectorFlagsAllow(Word self, Word edx_) { return callRegistersVia<bool>(k3_0071C060, game::exe::fn::unit::directorAllows, self, edx_); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
inline bool PlaneSquadron_LeaderIsUncommittedKamikaze(Word self) { return callVia<bool>(k3_007EDA90, game::exe::fn::planeSquadron::leaderIsUncommittedKamikaze, self); }
inline s32 Settings_ResetGameDefaults(Word self) { return callVia<s32>(k3_008D41C0, game::exe::fn::mission::resetGameSettings, self); }
inline s32 Settings_ResetAudioDefaults(Word self) { return callVia<s32>(k3_008D41F0, game::exe::fn::sound::BSP_Settings_ResetAudioDefaults, self); }
inline s32 Settings_ResetVideoDefaults(Word self, Word a1, Word a2) { return callVia<s32>(k3_008D4520, game::exe::fn::other::BSP_Settings_ResetVideoDefaults, self, {a1, a2}); }
inline s32 Settings_ResetControlDefaults(Word self) { return callVia<s32>(k3_008D4820, game::exe::fn::mission::resetControls, self); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::menu::applySettings, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
