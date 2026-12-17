// xmenu55c5a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu55c5a0e_types.h"

namespace game::xmenu55c5a0e {
constexpr u32 kFunction_ControlBindingScreen_OnRevertPromptResult = game::exe::fn::camera::BSP_ControlBindingScreen_OnRevertPromptResult;
constexpr u32 kText_Continue_Text = game::exe::var::text::Continue_Text;   // "Continue_Text"
constexpr u32 kText_ControlPresets = game::exe::var::text::ControlPresets;   // "ControlPresets"
constexpr u32 kText_FE_opt_acceptchanges = game::exe::var::text::FE_opt_acceptchanges;   // "FE.opt_acceptchanges"
constexpr u32 kText_FE_opt_cancel = game::exe::var::text::FE_opt_cancel;   // "FE.opt_cancel"
constexpr u32 kText_FE_opt_discard = game::exe::var::text::FE_opt_discard;   // "FE.opt_discard"
constexpr u32 kText_FE_opt_inverted = game::exe::var::text::FE_opt_inverted;   // "FE.opt_inverted"
constexpr u32 kText_FE_opt_normal = game::exe::var::text::FE_opt_normal;   // "FE.opt_normal"
constexpr u32 kText_GUI_limbo = game::exe::var::text::GUI_limbo;   // "GUI_limbo"
constexpr u32 kText_Ingame_Main_Listbox = game::exe::var::text::Ingame_Main_Listbox;   // "Ingame_Main_Listbox"
constexpr u32 kText_Left_Text = game::exe::var::text::Left_Text;   // "Left_Text"
constexpr u32 kText_MainListbox_Text = game::exe::var::text::MainListbox_Text;   // "MainListbox_Text"
constexpr u32 kText_Main_Listbox = game::exe::var::text::Main_Listbox;   // "Main_Listbox"
constexpr u32 kText_Message_Text = game::exe::var::text::Message_Text;   // "Message_Text"
constexpr u32 kText_Preset = game::exe::var::text::Preset;   // "Preset"
constexpr u32 kText_arrow_left_Icon = game::exe::var::text::arrow_left_Icon;   // "arrow_left_Icon"
constexpr u32 kText_arrow_right_Icon = game::exe::var::text::arrow_right_Icon;   // "arrow_right_Icon"
constexpr u32 kText_globals_accept = game::exe::var::text::globals_accept;   // "globals.accept"
constexpr u32 kText_var_Text = game::exe::var::text::var_Text;   // "var_Text"
inline s32& g_E086A0 = global<s32>(game::exe::var::data::data_E086A0);
inline s32& g_E086A4 = global<s32>(game::exe::var::data::data_E086A4);
inline s32& g_E086A8 = global<s32>(game::exe::var::data::data_E086A8);
inline s32& g_E086AC = global<s32>(game::exe::var::data::data_E086AC);
inline s32& g_E086B0 = global<s32>(game::exe::var::data::data_E086B0);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
inline float& g_E19498 = global<float>(game::exe::var::data::data_E19498);
inline float& g_E1949C = global<float>(game::exe::var::data::data_E1949C);
inline float& g_E194A0 = global<float>(game::exe::var::data::data_E194A0);
inline float& g_E194A4 = global<float>(game::exe::var::data::data_E194A4);
inline u8& g_E194A8 = global<u8>(game::exe::var::data::data_E194A8);
inline Ref<Object_24>& g_E194B4 = global<Ref<Object_24>>(game::exe::var::data::loadingScreen);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<FrontEndManager>& g_E198B8 = global<Ref<FrontEndManager>>(game::exe::var::menus::options);
inline Ref<Object_22>& g_E198C4 = global<Ref<Object_22>>(game::exe::var::view);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 GamepadForce_ClearAllChannels() { return callVia<s32>(k3_00A95CB0, game::exe::fn::camera::BSP_GamepadForce_ClearAllChannels, 0); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiWidget_SetLocalX(Word self, Word a1) { return callVia<s32>(k3_00AA78D0, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 memmove(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF87E0, game::exe::fn::other::memmove, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline LuaObject* LuaReader_DestroyStackInstance(Word self) { return callVia<LuaObject*>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 ControlBindingScreen_PositionMarker(Word self, Word a1) { return callVia<s32>(k3_00553B00, game::exe::fn::camera::BSP_ControlBindingScreen_PositionMarker, self, {a1}); }
inline bool NativeString_HasPrefixAt(Word self, Word a1, Word a2) { return callVia<bool>(k3_00553C80, game::exe::fn::other::BSP_NativeString_HasPrefixAt, self, {a1, a2}); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return callVia<InputSettings*>(k3_005547D0, game::exe::fn::mission::inputSettings, self); }
inline Object_10* STL_WordVectorMap_LowerBound(Word self, Word a1) { return callVia<Object_10*>(k3_005548C0, game::exe::fn::other::STL_WordVectorMap_LowerBound_005548C0, self, {a1}); }
inline s32* STL_Tree_MapIndex_StringSensitivity_N2C(Word self, Word a1) { return callVia<s32*>(k3_0055A9A0, game::exe::fn::other::STL_Tree_MapIndex_StringSensitivity_N2C_0055A9A0, self, {a1}); }
inline Object_8* STL_InputDeviceMap_Index_N9C(Word self, Word a1) { return callVia<Object_8*>(k3_0055C110, game::exe::fn::inputSettings::ofDevice, self, {a1}); }
inline s32 ControlBindingScreen_ShowConflictText(Word self) { return callVia<s32>(k3_0055C200, game::exe::fn::camera::BSP_ControlBindingScreen_ShowConflictText, self); }
inline s32 ControlBindingScreen_RefreshSelectedBinding(Word self) { return callVia<s32>(k3_0055C3B0, game::exe::fn::camera::BSP_ControlBindingScreen_RefreshSelectedBinding, self); }
inline s32 ControlBindingScreen_AdjustSetting(Word self, Word a1) { return callVia<s32>(k3_0055CCC0, game::exe::fn::controlBindingScreen::adjustSetting, self, {a1}); }
inline s32 ControlBindingScreen_RefreshPage(Word self, Word a1) { return callVia<s32>(k3_0055E3A0, game::exe::fn::controlBindingScreen::refreshPage, self, {a1}); }
inline s32 ControlBindingScreen_ConfirmOrNextDevice(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_ControlBindingScreen_ConfirmOrNextDevice, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 HudLimboScreen_SetState(Word self, Word a1) { return callVia<s32>(k3_00565FB0, game::exe::fn::planes::showLostScreen, self, {a1}); }
inline s32 ControlBindingScreen_SetSliderRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_005F3750, game::exe::fn::camera::BSP_ControlBindingScreen_SetSliderRow, self, edx_); }
inline s32 InGameHudRoot_ForceSelectUnit(Word self, Word edi_) { return callWith<s32>(game::exe::fn::inGameHudRoot::forceSelectUnit, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 GuiScroller_SetAutoScroll(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00683300, game::exe::fn::hud::BSP_GuiScroller_SetAutoScroll, self, {a1, a2, a3}); }
inline s32 GuiScroller_BeginThumbDrag(Word self) { return callVia<s32>(k3_00683A40, game::exe::fn::hud::BSP_GuiScroller_BeginThumbDrag, self); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::inputConfiguration::load, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 InputSettings_BindingSlotText(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006A9850, game::exe::fn::camera::BSP_InputSettings_BindingSlotText, self, {a1, a2, a3, a4}); }
inline s32 InputConfiguration_SetDeviceAxisValue(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006A9E70, game::exe::fn::camera::BSP_InputConfiguration_SetDeviceAxisValue, self, {a1, a2, a3}); }
inline s32 InputSettings_CopyShadowToPrimary(Word self) { return callVia<s32>(k3_006AA2D0, game::exe::fn::inputSettings::copyShadowToPrimary, self); }
inline u8 InputSettings_FindBindingConflict(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u8>(k3_006AAC50, game::exe::fn::camera::BSP_InputSettings_FindBindingConflict, self, {a1, a2, a3, a4}); }
inline s32 InputSettings_ReadKeyboardArchive(Word self, Word a1) { return callVia<s32>(k3_006ABA50, game::exe::fn::mission::readKeyboard, self, {a1}); }
}
}
