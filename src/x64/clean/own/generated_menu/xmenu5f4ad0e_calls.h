// xmenu5f4ad0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5f4ad0e_types.h"

namespace game::xmenu5f4ad0e {
constexpr u32 kFunction_OptionsScreen_ShowRestartNotice = game::exe::fn::other::BSP_OptionsScreen_ShowRestartNotice;
constexpr u32 kFunction_PromptResult_ApplyOptions = game::exe::fn::other::BSP_PromptResult_ApplyOptions;
constexpr u32 kFunction_StorageOperation_EmptyContinuation = game::exe::fn::session::nothingToDo;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_OptionsScreen = game::exe::var::rdata::rdata_CF3974;   // table of functions
constexpr u32 kTable_OptionsScreen_ = game::exe::var::rdata::rdata_CF3960;   // table of functions
constexpr u32 kTable_OptionsScreen__ = game::exe::var::rdata::rdata_CF3940;   // table of functions
constexpr u32 kText_CPU = game::exe::var::text::CPU;   // "CPU"
constexpr u32 kText_CPUSpeed = game::exe::var::text::CPUSpeed;   // "CPUSpeed"
constexpr u32 kText_D3D = game::exe::var::text::D3D;   // "D3D"
constexpr u32 kText_D3DID = game::exe::var::text::D3DID;   // "D3DID"
constexpr u32 kText_Elem = game::exe::var::text::Elem;   // "Elem_"
constexpr u32 kText_FE_opt_discardchanges = game::exe::var::text::FE_opt_discardchanges;   // "FE.opt_discardchanges"
constexpr u32 kText_FE_opt_title_game = game::exe::var::text::FE_opt_title_game;   // "FE.opt_title_game"
constexpr u32 kText_FE_opt_title_main = game::exe::var::text::FE_opt_title_main;   // "FE.opt_title_main"
constexpr u32 kText_GameId = game::exe::var::text::GameId;   // "GameId"
constexpr u32 kText_Ingame_Main_Listbox = game::exe::var::text::Ingame_Main_Listbox;   // "Ingame_Main_Listbox"
constexpr u32 kText_LandID = game::exe::var::text::LandID;   // "LandID"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_Memory = game::exe::var::text::Memory;   // "Memory"
constexpr u32 kText_OSVerzion = game::exe::var::text::OSVerzion;   // "OSVerzion"
constexpr u32 kText_PlayerID = game::exe::var::text::PlayerID;   // "PlayerID"
constexpr u32 kText_Resolution = game::exe::var::text::Resolution;   // "Resolution"
constexpr u32 kText_Sound = game::exe::var::text::Sound;   // "Sound"
constexpr u32 kText_Text = game::exe::var::text::Text_CF3A30;   // "_Text"
constexpr u32 kText_VGADriverVersion = game::exe::var::text::VGADriverVersion;   // "VGADriverVersion"
constexpr u32 kText_VideoCard = game::exe::var::text::VideoCard;   // "VideoCard"
constexpr u32 kText_bp = game::exe::var::text::bp;   // "bp"
constexpr u32 kText_llx = game::exe::var::text::llx;   // "%llx"
constexpr u32 kText_none = game::exe::var::text::none;   // "none"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CF3A84;   // " x "
inline Ref<char>* const table_E089F4 = &global<Ref<char>>(game::exe::var::data::stateTexts);
inline Ref<char>* const table_E08A38 = &global<Ref<char>>(game::exe::var::data::data_E08A38);
inline s32* const table_E08A48 = &global<s32>(game::exe::var::data::data_E08A48);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<MainMenuCommandOwner>& g_E1930C = global<Ref<MainMenuCommandOwner>>(game::exe::var::helpBar);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<Object_12>& g_E198AC = global<Ref<Object_12>>(game::exe::var::menus::main);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(game::exe::var::menus::options);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(game::exe::var::data::data_E1AED4);
inline s32& g_F88994 = global<s32>(game::exe::var::menu::cam4ScreenH);
inline s32& g_F88998 = global<s32>(game::exe::var::menu::screenHeight);
inline s32& g_F889F8 = global<s32>(game::exe::var::menu::revertVideoValue);
inline u8& g_F88A15 = global<u8>(game::exe::var::data::data_F88A15);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<Object_13>& g_F8A304 = global<Ref<Object_13>>(game::exe::var::data::onlineEntry);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Object_32>& g_F8BBF4 = global<Ref<Object_32>>(game::exe::var::inputDevices);
namespace exe {
inline s32 HardwareInfo_CpuSpeed(Word self) { return callVia<s32>(k3_0098C7F0, game::exe::fn::other::BSP_HardwareInfo_CpuSpeed, self); }
inline s32 HardwareInfo_MemorySize(Word self) { return callVia<s32>(k3_0098C800, game::exe::fn::other::BSP_HardwareInfo_MemorySize, self); }
inline char* function_98C810(Word self) { return callVia<char*>(k3_0098C810, game::exe::fn::menu::fn_98C810, self); }
inline char* HardwareInfo_GpuModelName(Word self) { return callVia<char*>(k3_0098C820, game::exe::fn::models::BSP_HardwareInfo_GpuModelName, self); }
inline s32 HardwareInfo_GpuDeviceId(Word self) { return callVia<s32>(k3_0098C870, game::exe::fn::other::BSP_HardwareInfo_GpuDeviceId, self); }
inline char* HardwareInfo_SoundDeviceName() { return callVia<char*>(k3_0098D3D0, game::exe::fn::sound::BSP_HardwareInfo_SoundDeviceName, 0); }
inline s32 HardwareInfo_Construct(Word self, Word a1) { return callVia<s32>(k3_009927D0, game::exe::fn::other::BSP_HardwareInfo_Construct, self, {a1}); }
inline s32 SystemOptions_ReadLanguageFromOptions() { return callVia<s32>(k3_00992830, game::exe::fn::other::BSP_SystemOptions_ReadLanguageFromOptions, 0); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline u64 XenonSystemManager_GetActiveXuid(Word self) { callVia<u32>(k3_00A3EB00, game::exe::fn::other::BSP_XenonSystemManager_GetActiveXuid, self); return bothWords(); }
inline s32 function_A4C2D0(Word a1) { return callVia<s32>(k3_00A4C2D0, game::exe::fn::menu::soundAnswerCall, 0, {a1}); }
inline bool InputManager_ActionsShareBinding(Word self, Word a1, Word a2) { return callVia<bool>(k3_00A92910, game::exe::fn::camera::BSP_InputManager_ActionsShareBinding, self, {a1, a2}); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline ControlBindingScreen* STL_inst(Word self, Word a1) { return callVia<ControlBindingScreen*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_ClearOtherTwo(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A9CDF0, game::exe::fn::hud::BSP_GuiListbox_ClearOtherTwo, self, edx_, {a1}); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiManager_ResetScreens(Word self) { return callVia<s32>(k3_00AA0F70, game::exe::fn::guiManager::resetScreens, self); }
inline GuiListbox* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiListbox*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 malloc(Word a1) { return call<s32>(game::exe::fn::shared::malloc, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline s32 function_49E150(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049E150, game::exe::fn::shared::fn_49E150, self, {a1, a2, a3, a4, a5}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 function_4C1710(Word self) { return callVia<s32>(k3_004C1710, game::exe::fn::menu::soundAnswerCall2, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 Game_RequestReturnToTitle(Word self) { return callVia<s32>(k3_004D7F90, game::exe::fn::other::BSP_Game_RequestReturnToTitle, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::frontEndFrame::setTitle, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 ControlLayout_GetButtonFlags(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00527CB0, game::exe::fn::other::BSP_ControlLayout_GetButtonFlags, self, {a1, a2, a3, a4}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return callVia<s32>(k3_00549620, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, self, {a1}); }
inline s32 OptionRow_Destruct(Word self) { return callVia<s32>(k3_005EFDC0, game::exe::fn::other::BSP_OptionRow_Destruct, self); }
inline s32 function_5EFF10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005EFF10, game::exe::fn::menu::fn_5EFF10, 0, {a1, a2, a3}); }
inline s32 OptionRow_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005EFFA0, game::exe::fn::other::BSP_OptionRow_Construct, self, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_SetRowValueText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005F0800, game::exe::fn::hud::BSP_OptionsScreen_SetRowValueText, self, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_RefreshHelpLine() { return callVia<s32>(k3_005F0CD0, game::exe::fn::optionsScreen::refreshHelpLine, 0); }
inline s32 NativeString_FromUnsigned(Word self, Word a1) { return callVia<s32>(k3_005F1750, game::exe::fn::other::BSP_NativeString_FromUnsigned_005f1750, self, {a1}); }
inline String* NativeString_ConstructSignedDecimal(Word self, Word a1) { return callVia<String*>(k3_005F1840, game::exe::fn::other::BSP_NativeString_ConstructSignedDecimal, self, {a1}); }
inline s32 OptionsScreen_BuildSettingsPage(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_005F24D0, game::exe::fn::other::BSP_OptionsScreen_BuildSettingsPage, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 ControlBindingScreen_SetSliderRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F3750, game::exe::fn::camera::BSP_ControlBindingScreen_SetSliderRow, self, edx_); }
inline s32 OptionsScreen_BuildControlPage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_BuildControlPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_5F4B20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005F4B20, game::exe::fn::other::fn_5F4B20, self, edx_, {a1, a2, a3, a4}); }
inline s32 OptionsScreen_RefreshGameRows(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_RefreshGameRows, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 OptionsSettings_CopyAssign(Word self, Word a1) { return callVia<s32>(k3_005F52C0, game::exe::fn::other::BSP_OptionsSettings_CopyAssign, self, {a1}); }
inline s32 OptionsScreen_BuildMainList(Word self, Word ebx_, Word edi_) { return callWith<s32>(game::exe::fn::optionsScreen::buildMainList, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}, {&Cpu::edi, edi_}}, {}); }
inline s32 OptionsScreen_BuildGamePage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_OptionsScreen_BuildGamePage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 function_5F5F80(Word self) { return callVia<s32>(k3_005F5F80, game::exe::fn::menu::fn_5F5F80, self); }
inline s32 STL_BitVector_Clear(Word self) { return callVia<s32>(k3_005F6190, game::exe::fn::mission::clearBits, self); }
inline s32 function_5F6530(Word self, Word a1) { return callVia<s32>(k3_005F6530, game::exe::fn::other::fn_5F6530, self, {a1}); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::inputConfiguration::load, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MetricsSystem_SendHardware(Word self, Word a1) { return callVia<s32>(k3_00753570, game::exe::fn::other::BSP_MetricsSystem_SendHardware, self, {a1}); }
inline u8 Settings_VideoModeDiffers(Word self, Word a1) { return callVia<u8>(k3_008D4210, game::exe::fn::other::BSP_Settings_VideoModeDiffers, self, {a1}); }
inline s32 Settings_SetXboxCompatibilityMode(Word self, Word a1) { return callVia<s32>(k3_008D44C0, game::exe::fn::mission::setXboxCompatible, self, {a1}); }
inline s32 function_8D45C0() { return callVia<s32>(k3_008D45C0, game::exe::fn::menu::fn_8D45C0, 0); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::menu::applySettings, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Settings_SaveToProfile(Word a1) { return callVia<s32>(k3_008D6C00, game::exe::fn::settings::save, 0, {a1}); }
inline s32 GameSettings_Construct(Word self) { return callVia<s32>(k3_008D7710, game::exe::fn::other::BSP_GameSettings_Construct, self); }
}
}
