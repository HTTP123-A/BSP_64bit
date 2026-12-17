// xmenu614600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu614600e_types.h"

namespace game::xmenu614600e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = game::exe::fn::app::BSP_NativeStringHeader_InitializeEmpty;
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kText_GUI_powerups_info = game::exe::var::text::GUI_powerups_info;   // "GUI_powerups_info"
constexpr u32 kText_GUI_support_full = game::exe::var::text::GUI_support_full;   // "GUI_support_full"
constexpr u32 kText_New_Group = game::exe::var::text::New_Group;   // "New_Group"
constexpr u32 kText_PUM1STUSE = game::exe::var::text::PUM1STUSE;   // "PUM1STUSE"
constexpr u32 kText_PUMPERMANENT = game::exe::var::text::PUMPERMANENT;   // "PUMPERMANENT"
constexpr u32 kText_center_Group = game::exe::var::text::center_Group;   // "center_Group"
constexpr u32 kText_color_Icon = game::exe::var::text::color_Icon;   // "color_Icon"
constexpr u32 kText_command_Icon = game::exe::var::text::command_Icon;   // "command_Icon"
constexpr u32 kText_empty_circle_Icon = game::exe::var::text::empty_circle_Icon;   // "empty_circle_Icon"
constexpr u32 kText_icon_Icon = game::exe::var::text::icon_Icon;   // "icon_Icon"
constexpr u32 kText_ingame_pum_annoying_message_pc = game::exe::var::text::ingame_pum_annoying_message_pc;   // "ingame.pum_annoying_message_pc"
constexpr u32 kText_ingame_pum_annoying_message_xbox = game::exe::var::text::ingame_pum_annoying_message_xbox;   // "ingame.pum_annoying_message_xbox"
constexpr u32 kText_left_circle_Icon = game::exe::var::text::left_circle_Icon;   // "left_circle_Icon"
constexpr u32 kText_plane_Icon = game::exe::var::text::plane_Icon;   // "plane_Icon"
constexpr u32 kText_power_up_Group = game::exe::var::text::power_up_Group;   // "power_up_Group"
constexpr u32 kText_radar_Icon = game::exe::var::text::radar_Icon;   // "radar_Icon"
constexpr u32 kText_radar_sweep = game::exe::var::text::radar_sweep;   // "radar_sweep"
constexpr u32 kText_right_circle_Icon = game::exe::var::text::right_circle_Icon;   // "right_circle_Icon"
constexpr u32 kText_sipp_Icon = game::exe::var::text::sipp_Icon;   // "sipp_Icon"
constexpr u32 kText_szub_Icon = game::exe::var::text::szub_Icon;   // "szub_Icon"
constexpr u32 kText_text_Text = game::exe::var::text::text_Text;   // "text_Text"
constexpr u32 kText_tile_Icon = game::exe::var::text::tile_Icon;   // "tile_Icon"
inline Ref<Object_28>& g_E188A8 = global<Ref<Object_28>>(game::exe::var::theGame);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(game::exe::var::view);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
namespace exe {
inline s32 GuiListbox_GetSelectedData(Word self) { return callVia<s32>(k3_00A9C990, game::exe::fn::listbox::rowData, self); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_31* GuiWidget_GetSize(Word self) { return callVia<Object_31*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline String* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<String*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, self, {a1, a2, a3}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, game::exe::fn::hud::BSP_GuiIcon_AddState, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline Object_39* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_39*>(k3_00443490, game::exe::fn::gun::loadedClass, self, edx_); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004685A0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, self, {a1, a2, a3, a4, a5}); }
inline Object_69* InputManager_GetSingleton(Word self) { return callVia<Object_69*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 HudCounters_HideUnderManagerPanel(Word self) { return callVia<s32>(k3_00528F70, game::exe::fn::hud::BSP_HudCounters_HideUnderManagerPanel, self); }
inline s32 HudCounters_RestoreHiddenA5(Word self, Word eax_) { return callWith<s32>(game::exe::fn::hud::BSP_HudCounters_RestoreHiddenA5, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, game::exe::fn::hud::BSP_HudCounters_Relayout, self); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline HudPowerupCarousel* function_59AE20(Word self) { return callVia<HudPowerupCarousel*>(k3_0059AE20, game::exe::fn::menu::fn_59AE20, self); }
inline Ref<Object_35>* function_59AE40(Word self, Word a1) { return callVia<Ref<Object_35>*>(k3_0059AE40, game::exe::fn::menu::fn_59AE40, self, {a1}); }
inline s32 HudPowerupCarousel_AnimateScroll(Word self, Word a1) { return callVia<s32>(k3_006113A0, game::exe::fn::models::BSP_HudPowerupCarousel_AnimateScroll, self, {a1}); }
inline s32 HudPowerupManagerScreen_TickSlide(Word self, Word a1) { return callVia<s32>(k3_00611770, game::exe::fn::hud::BSP_HudPowerupManagerScreen_TickSlide, self, {a1}); }
inline s32 HudPowerupManagerScreen_TickResetFade(Word self, Word a1) { return callVia<s32>(k3_00611AE0, game::exe::fn::hud::BSP_HudPowerupManagerScreen_TickResetFade, self, {a1}); }
inline bool function_611C50(Word self, Word a1) { return callVia<bool>(k3_00611C50, game::exe::fn::other::fn_611C50, self, {a1}); }
inline bool function_611C80(Word self, Word a1) { return callVia<bool>(k3_00611C80, game::exe::fn::menu::fn_611C80, self, {a1}); }
inline s32 HudPowerupManagerScreen_TickLabelFade(Word self, Word a1) { return callVia<s32>(k3_00612B70, game::exe::fn::hud::BSP_HudPowerupManagerScreen_TickLabelFade, self, {a1}); }
inline Object_21* STL_StringMapCI_LowerBound(Word self, Word a1) { return callVia<Object_21*>(k3_00613900, game::exe::fn::other::STL_StringMapCI_LowerBound, self, {a1}); }
inline s32 STL_IntMap_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00614060, game::exe::fn::other::STL_IntMap_Find, self, {a1, a2}); }
inline s32 HudPowerupManagerScreen_BindSupportWidgets(Word self) { return callVia<s32>(k3_00614320, game::exe::fn::hud::BSP_HudPowerupManagerScreen_BindSupportWidgets, self); }
inline s32 function_615C90(Word self, Word a1) { return callVia<s32>(k3_00615C90, game::exe::fn::other::fn_615C90, self, {a1}); }
inline Ref<String>* STL_Map_Subscript_6170F0(Word self, Word a1) { return callVia<Ref<String>*>(k3_006170F0, game::exe::fn::script::STL_Map_Subscript_006170F0, self, {a1}); }
inline s32* STL_Map_Subscript(Word self, Word a1) { return callVia<s32*>(k3_006171B0, game::exe::fn::script::STL_Map_Subscript_006171B0, self, {a1}); }
inline s32 HudPowerupManagerScreen_UpdatePowerupBars(Word self) { return callVia<s32>(k3_00617470, game::exe::fn::hud::BSP_HudPowerupManagerScreen_UpdatePowerupBars, self); }
inline u16* STL_StringMapCI_Subscript(Word self, Word a1) { return callVia<u16*>(k3_00617870, game::exe::fn::script::STL_StringMapCI_Subscript, self, {a1}); }
inline s32 HudPowerupCarousel_RebuildSlots(Word self) { return callVia<s32>(k3_006179D0, game::exe::fn::hud::BSP_HudPowerupCarousel_RebuildSlots, self); }
inline s32 HudPowerupCarousel_RefreshSelectedLabel(Word self) { return callVia<s32>(k3_00618980, game::exe::fn::hud::BSP_HudPowerupCarousel_RefreshSelectedLabel, self); }
inline s32 HudPowerupManagerScreen_RebuildSecondSlots(Word self) { return callVia<s32>(k3_006191A0, game::exe::fn::hud::BSP_HudPowerupManagerScreen_RebuildSecondSlots, self); }
inline s32 HudPowerupManagerScreen_RefreshSecondRows(Word self) { return callVia<s32>(k3_00619AE0, game::exe::fn::hud::BSP_HudPowerupManagerScreen_RefreshSecondRows, self); }
inline s32 HudPowerupCarousel_Update(Word self, Word a1) { return callVia<s32>(k3_00619C50, game::exe::fn::hud::BSP_HudPowerupCarousel_Update, self, {a1}); }
inline s32 HudPowerupManagerScreen_AssignLists(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0061A400, game::exe::fn::hud::BSP_HudPowerupManagerScreen_AssignLists, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 HudPowerupManagerScreen_UpdateSelection(Word self) { return callVia<s32>(k3_0061A6C0, game::exe::fn::hud::BSP_HudPowerupManagerScreen_UpdateSelection, self); }
inline s32 HudPowerupManagerScreen_TickSecondFade(Word self, Word a1) { return callVia<s32>(k3_0061AFF0, game::exe::fn::hud::BSP_HudPowerupManagerScreen_TickSecondFade, self, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return callVia<s32>(k3_0061B0F0, game::exe::fn::powerups::refresh, self); }
inline s32 HudSupportManager_DeleteSlotClones(Word self) { return callVia<s32>(k3_00652A60, game::exe::fn::hud::BSP_HudSupportManager_DeleteSlotClones, self); }
inline s32 HudSupportManager_ShowArrowsF8(Word self) { return callVia<s32>(k3_00652AA0, game::exe::fn::hud::BSP_HudSupportManager_ShowArrowsF8, self); }
inline s32 HudSupportManager_HideArrowsF8(Word self) { return callVia<s32>(k3_00652AD0, game::exe::fn::hud::BSP_HudSupportManager_HideArrowsF8, self); }
inline s32 HudSupportManager_ShowArrows100(Word self) { return callVia<s32>(k3_00652B00, game::exe::fn::hud::BSP_HudSupportManager_ShowArrows100, self); }
inline s32 HudSupportManager_HideArrows100(Word self) { return callVia<s32>(k3_00652B30, game::exe::fn::hud::BSP_HudSupportManager_HideArrows100, self); }
inline s32 HudSupportManager_RebindSlots(Word self) { return callVia<s32>(k3_0065D220, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots, self); }
inline s32 SupportManager_PlayUnitToUnitSound(Word self) { return callVia<s32>(k3_0065F6B0, game::exe::fn::sound::BSP_SupportManager_PlayUnitToUnitSound, self); }
inline s32 SupportManager_PlayLeftRightSound(Word self) { return callVia<s32>(k3_0065F800, game::exe::fn::sound::BSP_SupportManager_PlayLeftRightSound, self); }
inline s32 SupportManager_PlayOpenSound(Word self) { return callVia<s32>(k3_0065F950, game::exe::fn::sound::BSP_SupportManager_PlayOpenSound, self); }
inline s32 SupportManager_PlayCloseSound(Word self) { return callVia<s32>(k3_0065FAA0, game::exe::fn::sound::BSP_SupportManager_PlayCloseSound, self); }
inline bool HudSupportManagerScreen_HasAvailableEntries(Word self) { return callVia<bool>(k3_0066FFA0, game::exe::fn::hud::BSP_HudSupportManagerScreen_HasAvailableEntries, self); }
inline s32 HudWarningScreen_SetWarning2Text(Word self, Word a1, Word a2) { return callVia<s32>(k3_00682BD0, game::exe::fn::hud::BSP_HudWarningScreen_SetWarning2Text, self, {a1, a2}); }
inline String* AwardTracker_CopyActiveHintName(Word self, Word a1) { return callVia<String*>(k3_0068E5B0, game::exe::fn::awardTracker::copyActiveHintName, self, {a1}); }
inline u8 AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<u8>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline bool AwardTracker_IsActiveHintBlocking(Word self, Word a1) { return callVia<bool>(k3_00690B00, game::exe::fn::awardTracker::isActiveHintBlocking, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 PowerUpManager_CollectActive(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_008E9AF0, game::exe::fn::other::BSP_PowerUpManager_CollectActive, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 PowerUpManager_UseItemLocal(Word self, Word a1) { return callVia<s32>(k3_008EB6E0, game::exe::fn::other::BSP_PowerUpManager_UseItemLocal, self, {a1}); }
inline Object_38* class_loadout_record(Word self, Word a1) { return callVia<Object_38*>(k3_009552E0, game::exe::fn::rack::loadoutOf, self, {a1}); }
}
}
