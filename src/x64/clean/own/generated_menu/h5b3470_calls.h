#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5b3470_types.h"

namespace game::h5b3470 {
constexpr u32 kText_All_Group = 0xCF0D38;   // "All_Group"
constexpr u32 kText_BushGroup = 0xCF00CC;   // "BushGroup"
constexpr u32 kText_HealthTemplate2_Icon = 0xCF0C60;   // "HealthTemplate2_Icon"
constexpr u32 kText_HealthTemplate_Icon = 0xCF0CA8;   // "HealthTemplate_Icon"
constexpr u32 kText_JapCaptureTemplate_Icon = 0xCF0C90;   // "JapCaptureTemplate_Icon"
constexpr u32 kText_MAP1STUSE = 0xCF0BB0;   // "MAP1STUSE"
constexpr u32 kText_MAPPERMANENT = 0xCEDA00;   // "MAPPERMANENT"
constexpr u32 kText_PlayerNameTemplate_Text = 0xCF0D20;   // "PlayerNameTemplate_Text"
constexpr u32 kText_PlayerTalkingTemplate_Icon = 0xCF0D04;   // "PlayerTalkingTemplate_Icon"
constexpr u32 kText_PupTemplate_Icon = 0xCF0CD4;   // "PupTemplate_Icon"
constexpr u32 kText_Terrain_Visibility_Group = 0xCF00D8;   // "Terrain Visibility Group"
constexpr u32 kText_USCaptureTemplate_Icon = 0xCF0C78;   // "USCaptureTemplate_Icon"
constexpr u32 kText_WarningTemplate_Icon = 0xCF0CBC;   // "WarningTemplate_Icon"
constexpr u32 kText_actunit_Icon = 0xCF0CE8;   // "actunit_Icon"
constexpr u32 kText_distance_A_Icon = 0xCF0C50;   // "distance_A_Icon"
constexpr u32 kText_distance_B_Icon = 0xCF0C40;   // "distance_B_Icon"
constexpr u32 kText_filter_Text = 0xCEE938;   // "filter_Text"
constexpr u32 kText_filter_item_Icon = 0xCF0BD0;   // "filter_item_Icon"
constexpr u32 kText_filter_panel2_Icon = 0xCF0BBC;   // "filter_panel2_Icon"
constexpr u32 kText_filter_panel_Icon = 0xCF0BE4;   // "filter_panel_Icon"
constexpr u32 kText_map_class_Icon = 0xCED798;   // "map_class_Icon"
constexpr u32 kText_map_corner_Icon = 0xCF0C30;   // "map_corner_Icon"
constexpr u32 kText_mission_HL_Icon = 0xCF0BF8;   // "mission_HL_Icon"
constexpr u32 kText_popup_FrameBox = 0xCF0C20;   // "popup_FrameBox"
constexpr u32 kText_radio_Icon = 0xCF0CF8;   // "radio_Icon"
constexpr u32 kText_select_Icon = 0xCF0C14;   // "select_Icon"
constexpr u32 kText_target_Icon = 0xCF0C08;   // "target_Icon"
constexpr u32 kText_unit_name_Text = 0xCED824;   // "unit_name_Text"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline Ref<Object_6>& g_E188D8 = global<Ref<Object_6>>(0xE188D8);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(0xE198C4);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
inline Ref<TerrainRenderObject>& g_F8C210 = global<Ref<TerrainRenderObject>>(0xF8C210);
namespace exe {
inline s32 SoundManager_PushPopSpeechDuck(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA7D120, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GuiManager_SetCursorPosition(Word self, Word a1, Word a2) { return call<s32>(0xAA1FA0, self, {a1, a2}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<s32>(0xAA7E00, self, {a1, a2}); }
inline Object_14* TerrainRenderObject_GetField3C_Provisional(Word self) { return call<Object_14*>(0xAD56D0, self); }
inline Object_15* Node_GetNameHeader(Word self) { return call<Object_15*>(0xB6D800, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return call<s32>(0xB6D890, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 HudCounters_HideUnderScreen54(Word self) { return callVia<s32>(k3_005293B0, 0x5293B0, self); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, 0x54E610, self); }
inline s32 PointerArray_Reserve(Word self, Word a1) { return call<s32>(0x59E5E0, self, {a1}); }
inline Object_14* PointerArray_Resize(Word self, Word a1) { return call<Object_14*>(0x59FCE0, self, {a1}); }
inline s32 function_5A0AC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5A0AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5A5A80(Word self, Word a1, Word a2) { return call<s32>(0x5A5A80, self, {a1, a2}); }
inline s32 HudMapScreen_LoadBackground(Word self) { return call<s32>(0x5B2D70, self); }
inline s32 HudPanel_SetVisible3(Word self, Word a1) { return call<s32>(0x5BCA30, self, {a1}); }
inline Object_9* InGameHud_GetControlledUnit() { return call<Object_9*>(0x644230, 0); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return call<s32>(0x68E420, self); }
inline u8 AwardTracker_HasHintBeenShown(Word self, Word a1) { return call<u8>(0x68E600, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
}
}
