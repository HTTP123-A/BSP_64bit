// xmenu614600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu614600e_types.h"

namespace game::xmenu614600e {
constexpr u32 kFunction_NativeStringHeader_InitializeEmpty = 0x415270;
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kText_GUI_powerups_info = 0xCF4D38;   // "GUI_powerups_info"
constexpr u32 kText_GUI_support_full = 0xCF4D4C;   // "GUI_support_full"
constexpr u32 kText_New_Group = 0xCED184;   // "New_Group"
constexpr u32 kText_PUM1STUSE = 0xCF4E30;   // "PUM1STUSE"
constexpr u32 kText_PUMPERMANENT = 0xCF4E20;   // "PUMPERMANENT"
constexpr u32 kText_center_Group = 0xCF4CD4;   // "center_Group"
constexpr u32 kText_color_Icon = 0xCF4CB8;   // "color_Icon"
constexpr u32 kText_command_Icon = 0xCF4C78;   // "command_Icon"
constexpr u32 kText_empty_circle_Icon = 0xCF4CF0;   // "empty_circle_Icon"
constexpr u32 kText_icon_Icon = 0xCED9C0;   // "icon_Icon"
constexpr u32 kText_ingame_pum_annoying_message_pc = 0xCF4E68;   // "ingame.pum_annoying_message_pc"
constexpr u32 kText_ingame_pum_annoying_message_xbox = 0xCF4E44;   // "ingame.pum_annoying_message_xbox"
constexpr u32 kText_left_circle_Icon = 0xCF4D18;   // "left_circle_Icon"
constexpr u32 kText_plane_Icon = 0xCF4C88;   // "plane_Icon"
constexpr u32 kText_power_up_Group = 0xCF4CC4;   // "power_up_Group"
constexpr u32 kText_radar_Icon = 0xCF4CAC;   // "radar_Icon"
constexpr u32 kText_radar_sweep = 0xCF4E14;   // "radar_sweep"
constexpr u32 kText_right_circle_Icon = 0xCF4D04;   // "right_circle_Icon"
constexpr u32 kText_sipp_Icon = 0xCF4CA0;   // "sipp_Icon"
constexpr u32 kText_szub_Icon = 0xCF4C94;   // "szub_Icon"
constexpr u32 kText_text_Text = 0xCF4D2C;   // "text_Text"
constexpr u32 kText_tile_Icon = 0xCF4CE4;   // "tile_Icon"
inline Ref<Object_28>& g_E188A8 = global<Ref<Object_28>>(0xE188A8);
inline Ref<Object_15>& g_E198C4 = global<Ref<Object_15>>(0xE198C4);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
namespace exe {
inline s32 GuiListbox_GetSelectedData(Word self) { return call<s32>(0xA9C990, self); }
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_31* GuiWidget_GetSize(Word self) { return call<Object_31*>(0xAA6740, self); }
inline String* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<String*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GUI_SetStateTextureAndUV(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB2690, 0xAB2690, self, {a1, a2, a3}); }
inline s32 GuiIcon_AddState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AB64C0, 0xAB64C0, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline Object_39* DeviceClass_ResolveAndActivate(Word self, Word edx_) { return callRegistersVia<Object_39*>(k3_00443490, 0x443490, self, edx_); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4685A0, self, {a1, a2, a3, a4, a5}); }
inline Object_69* InputManager_GetSingleton(Word self) { return call<Object_69*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, 0x4F60E0, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x4F6210, self, {a1}); }
inline s32 HudCounters_HideUnderManagerPanel(Word self) { return call<s32>(0x528F70, self); }
inline s32 HudCounters_RestoreHiddenA5(Word self, Word eax_) { return callWith<s32>(0x529060, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, 0x529A30, self); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, 0x54E610, self); }
inline HudPowerupCarousel* function_59AE20(Word self) { return call<HudPowerupCarousel*>(0x59AE20, self); }
inline Ref<Object_35>* function_59AE40(Word self, Word a1) { return call<Ref<Object_35>*>(0x59AE40, self, {a1}); }
inline s32 HudPowerupCarousel_AnimateScroll(Word self, Word a1) { return call<s32>(0x6113A0, self, {a1}); }
inline s32 HudPowerupManagerScreen_TickSlide(Word self, Word a1) { return callVia<s32>(k3_00611770, 0x611770, self, {a1}); }
inline s32 HudPowerupManagerScreen_TickResetFade(Word self, Word a1) { return callVia<s32>(k3_00611AE0, 0x611AE0, self, {a1}); }
inline bool function_611C50(Word self, Word a1) { return call<bool>(0x611C50, self, {a1}); }
inline bool function_611C80(Word self, Word a1) { return call<bool>(0x611C80, self, {a1}); }
inline s32 HudPowerupManagerScreen_TickLabelFade(Word self, Word a1) { return callVia<s32>(k3_00612B70, 0x612B70, self, {a1}); }
inline Object_21* STL_StringMapCI_LowerBound(Word self, Word a1) { return call<Object_21*>(0x613900, self, {a1}); }
inline s32 STL_IntMap_Find(Word self, Word a1, Word a2) { return call<s32>(0x614060, self, {a1, a2}); }
inline s32 HudPowerupManagerScreen_BindSupportWidgets(Word self) { return call<s32>(0x614320, self); }
inline s32 function_615C90(Word self, Word a1) { return call<s32>(0x615C90, self, {a1}); }
inline Ref<String>* STL_Map_Subscript_6170F0(Word self, Word a1) { return call<Ref<String>*>(0x6170F0, self, {a1}); }
inline s32* STL_Map_Subscript(Word self, Word a1) { return call<s32*>(0x6171B0, self, {a1}); }
inline s32 HudPowerupManagerScreen_UpdatePowerupBars(Word self) { return callVia<s32>(k3_00617470, 0x617470, self); }
inline u16* STL_StringMapCI_Subscript(Word self, Word a1) { return call<u16*>(0x617870, self, {a1}); }
inline s32 HudPowerupCarousel_RebuildSlots(Word self) { return call<s32>(0x6179D0, self); }
inline s32 HudPowerupCarousel_RefreshSelectedLabel(Word self) { return callVia<s32>(k3_00618980, 0x618980, self); }
inline s32 HudPowerupManagerScreen_RebuildSecondSlots(Word self) { return callVia<s32>(k3_006191A0, 0x6191A0, self); }
inline s32 HudPowerupManagerScreen_RefreshSecondRows(Word self) { return call<s32>(0x619AE0, self); }
inline s32 HudPowerupCarousel_Update(Word self, Word a1) { return call<s32>(0x619C50, self, {a1}); }
inline s32 HudPowerupManagerScreen_AssignLists(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0061A400, 0x61A400, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 HudPowerupManagerScreen_UpdateSelection(Word self) { return call<s32>(0x61A6C0, self); }
inline s32 HudPowerupManagerScreen_TickSecondFade(Word self, Word a1) { return call<s32>(0x61AFF0, self, {a1}); }
inline s32 HudPowerupManagerScreen_RebuildLists(Word self) { return call<s32>(0x61B0F0, self); }
inline s32 HudSupportManager_DeleteSlotClones(Word self) { return call<s32>(0x652A60, self); }
inline s32 HudSupportManager_ShowArrowsF8(Word self) { return call<s32>(0x652AA0, self); }
inline s32 HudSupportManager_HideArrowsF8(Word self) { return call<s32>(0x652AD0, self); }
inline s32 HudSupportManager_ShowArrows100(Word self) { return call<s32>(0x652B00, self); }
inline s32 HudSupportManager_HideArrows100(Word self) { return call<s32>(0x652B30, self); }
inline s32 HudSupportManager_RebindSlots(Word self) { return call<s32>(0x65D220, self); }
inline s32 SupportManager_PlayUnitToUnitSound(Word self) { return callVia<s32>(k3_0065F6B0, 0x65F6B0, self); }
inline s32 SupportManager_PlayLeftRightSound(Word self) { return callVia<s32>(k3_0065F800, 0x65F800, self); }
inline s32 SupportManager_PlayOpenSound(Word self) { return callVia<s32>(k3_0065F950, 0x65F950, self); }
inline s32 SupportManager_PlayCloseSound(Word self) { return call<s32>(0x65FAA0, self); }
inline bool HudSupportManagerScreen_HasAvailableEntries(Word self) { return call<bool>(0x66FFA0, self); }
inline s32 HudWarningScreen_SetWarning2Text(Word self, Word a1, Word a2) { return callVia<s32>(k3_00682BD0, 0x682BD0, self, {a1, a2}); }
inline String* AwardTracker_CopyActiveHintName(Word self, Word a1) { return call<String*>(0x68E5B0, self, {a1}); }
inline u8 AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<u8>(0x68E600, self, {a1}); }
inline bool AwardTracker_IsActiveHintBlocking(Word self, Word a1) { return callVia<bool>(k3_00690B00, 0x690B00, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 PowerUpManager_CollectActive(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x8E9AF0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 PowerUpManager_UseItemLocal(Word self, Word a1) { return call<s32>(0x8EB6E0, self, {a1}); }
inline Object_38* class_loadout_record(Word self, Word a1) { return callVia<Object_38*>(k3_009552E0, 0x9552E0, self, {a1}); }
}
}
