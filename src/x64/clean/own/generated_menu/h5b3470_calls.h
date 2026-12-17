#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5b3470_types.h"

namespace game::h5b3470 {
constexpr u32 kText_All_Group = game::exe::var::text::All_Group;   // "All_Group"
constexpr u32 kText_BushGroup = game::exe::var::text::BushGroup;   // "BushGroup"
constexpr u32 kText_HealthTemplate2_Icon = game::exe::var::text::HealthTemplate2_Icon;   // "HealthTemplate2_Icon"
constexpr u32 kText_HealthTemplate_Icon = game::exe::var::text::HealthTemplate_Icon;   // "HealthTemplate_Icon"
constexpr u32 kText_JapCaptureTemplate_Icon = game::exe::var::text::JapCaptureTemplate_Icon;   // "JapCaptureTemplate_Icon"
constexpr u32 kText_MAP1STUSE = game::exe::var::text::MAP1STUSE;   // "MAP1STUSE"
constexpr u32 kText_MAPPERMANENT = game::exe::var::text::MAPPERMANENT;   // "MAPPERMANENT"
constexpr u32 kText_PlayerNameTemplate_Text = game::exe::var::text::PlayerNameTemplate_Text;   // "PlayerNameTemplate_Text"
constexpr u32 kText_PlayerTalkingTemplate_Icon = game::exe::var::text::PlayerTalkingTemplate_Icon;   // "PlayerTalkingTemplate_Icon"
constexpr u32 kText_PupTemplate_Icon = game::exe::var::text::PupTemplate_Icon;   // "PupTemplate_Icon"
constexpr u32 kText_Terrain_Visibility_Group = game::exe::var::text::Terrain_Visibility_Group;   // "Terrain Visibility Group"
constexpr u32 kText_USCaptureTemplate_Icon = game::exe::var::text::USCaptureTemplate_Icon;   // "USCaptureTemplate_Icon"
constexpr u32 kText_WarningTemplate_Icon = game::exe::var::text::WarningTemplate_Icon;   // "WarningTemplate_Icon"
constexpr u32 kText_actunit_Icon = game::exe::var::text::actunit_Icon;   // "actunit_Icon"
constexpr u32 kText_distance_A_Icon = game::exe::var::text::distance_A_Icon;   // "distance_A_Icon"
constexpr u32 kText_distance_B_Icon = game::exe::var::text::distance_B_Icon;   // "distance_B_Icon"
constexpr u32 kText_filter_Text = game::exe::var::text::filter_Text;   // "filter_Text"
constexpr u32 kText_filter_item_Icon = game::exe::var::text::filter_item_Icon;   // "filter_item_Icon"
constexpr u32 kText_filter_panel2_Icon = game::exe::var::text::filter_panel2_Icon;   // "filter_panel2_Icon"
constexpr u32 kText_filter_panel_Icon = game::exe::var::text::filter_panel_Icon;   // "filter_panel_Icon"
constexpr u32 kText_map_class_Icon = game::exe::var::text::map_class_Icon;   // "map_class_Icon"
constexpr u32 kText_map_corner_Icon = game::exe::var::text::map_corner_Icon;   // "map_corner_Icon"
constexpr u32 kText_mission_HL_Icon = game::exe::var::text::mission_HL_Icon;   // "mission_HL_Icon"
constexpr u32 kText_popup_FrameBox = game::exe::var::text::popup_FrameBox;   // "popup_FrameBox"
constexpr u32 kText_radio_Icon = game::exe::var::text::radio_Icon;   // "radio_Icon"
constexpr u32 kText_select_Icon = game::exe::var::text::select_Icon;   // "select_Icon"
constexpr u32 kText_target_Icon = game::exe::var::text::target_Icon;   // "target_Icon"
constexpr u32 kText_unit_name_Text = game::exe::var::text::unit_name_Text;   // "unit_name_Text"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline Ref<Object_6>& g_E188D8 = global<Ref<Object_6>>(game::exe::var::playerObject);
inline Ref<Object_7>& g_E198C4 = global<Ref<Object_7>>(game::exe::var::view);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
inline Ref<TerrainRenderObject>& g_F8C210 = global<Ref<TerrainRenderObject>>(game::exe::var::hotScene::detailOptions);
namespace exe {
inline s32 SoundManager_PushPopSpeechDuck(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::sound::BSP_SoundManager_PushPopSpeechDuck, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GuiManager_SetCursorPosition(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA1FA0, game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, self, {a1, a2}); }
inline s32 GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline Object_14* TerrainRenderObject_GetField3C_Provisional(Word self) { return callVia<Object_14*>(k3_00AD56D0, game::exe::fn::render::BSP_TerrainRenderObject_GetField3C_Provisional, self); }
inline Object_15* Node_GetNameHeader(Word self) { return callVia<Object_15*>(k3_00B6D800, game::exe::fn::node::nameOf, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word a1) { return callVia<s32>(k3_00B6D890, game::exe::fn::ship::initModel, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 HudCounters_HideUnderScreen54(Word self) { return callVia<s32>(k3_005293B0, game::exe::fn::hud::BSP_HudCounters_HideUnderScreen54, self); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline s32 PointerArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_0059E5E0, game::exe::fn::other::BSP_PointerArray_Reserve, self, {a1}); }
inline Object_14* PointerArray_Resize(Word self, Word a1) { return callVia<Object_14*>(k3_0059FCE0, game::exe::fn::other::BSP_PointerArray_Resize, self, {a1}); }
inline s32 function_5A0AC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005A0AC0, game::exe::fn::other::fn_5A0AC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5A5A80(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A5A80, game::exe::fn::other::fn_5A5A80, self, {a1, a2}); }
inline s32 HudMapScreen_LoadBackground(Word self) { return callVia<s32>(k3_005B2D70, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground, self); }
inline s32 HudPanel_SetVisible3(Word self, Word a1) { return callVia<s32>(k3_005BCA30, game::exe::fn::hud::BSP_HudPanel_SetVisible3, self, {a1}); }
inline Object_9* InGameHud_GetControlledUnit() { return callVia<Object_9*>(k3_00644230, game::exe::fn::hud::BSP_InGameHud_GetControlledUnit, 0); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return callVia<s32>(k3_0068E420, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, self); }
inline u8 AwardTracker_HasHintBeenShown(Word self, Word a1) { return callVia<u8>(k3_0068E600, game::exe::fn::awardTracker::hasHintBeenShown, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
}
}
