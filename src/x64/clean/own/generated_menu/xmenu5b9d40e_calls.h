// xmenu5b9d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5b9d40e_types.h"

namespace game::xmenu5b9d40e {
constexpr u32 kFunction_Record14_Clear = game::exe::fn::other::BSP_Record14_Clear_005b7fa0;
constexpr u32 kFunction_VoiceSlot_Destroy = game::exe::fn::sound::BSP_VoiceSlot_Destroy;
constexpr u32 kTable_HudMinimapIconEntry = game::exe::var::rdata::hudMinimapIconEntryVtable;   // table of functions
constexpr u32 kTable_HudMinimapMarker = game::exe::var::rdata::hudMinimapMarkerVtable;   // table of functions
constexpr u32 kTable_Unknown = game::exe::var::rdata::rdata_CF0ED8;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_item_building_Icon = game::exe::var::text::item_building_Icon;   // "item_building_Icon"
constexpr u32 kText_item_marker_Icon = game::exe::var::text::item_marker_Icon;   // "item_marker_Icon"
constexpr u32 kText_item_plane_Icon = game::exe::var::text::item_plane_Icon;   // "item_plane_Icon"
constexpr u32 kText_item_ship_Icon = game::exe::var::text::item_ship_Icon;   // "item_ship_Icon"
constexpr u32 kText_item_sub_Icon = game::exe::var::text::item_sub_Icon;   // "item_sub_Icon"
constexpr u32 kText_minimap_compass_Icon = game::exe::var::text::minimap_compass_Icon;   // "minimap_compass_Icon"
constexpr u32 kText_minimap_dir_Icon = game::exe::var::text::minimap_dir_Icon;   // "minimap_dir_Icon"
constexpr u32 kText_minimap_units_blue_Group = game::exe::var::text::minimap_units_blue_Group;   // "minimap_units_blue_Group"
constexpr u32 kText_minimap_units_grey_Group = game::exe::var::text::minimap_units_grey_Group;   // "minimap_units_grey_Group"
constexpr u32 kText_minimap_units_red_Group = game::exe::var::text::minimap_units_red_Group;   // "minimap_units_red_Group"
constexpr u32 kText_minimap_units_silver_Group = game::exe::var::text::minimap_units_silver_Group;   // "minimap_units_silver_Group"
constexpr u32 kText_minimap_units_white_Group = game::exe::var::text::minimap_units_white_Group;   // "minimap_units_white_Group"
constexpr u32 kText_minimap_units_yellow_Group = game::exe::var::text::minimap_units_yellow_Group;   // "minimap_units_yellow_Group"
constexpr u32 kText_sound_messages_warning_warning_enemy_rad = game::exe::var::text::sound_messages_warning_warning_enemy_rad;   // "sound/messages/warning/warning_enemy_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_fighter_r = game::exe::var::text::sound_messages_warning_warning_fighter_r;   // "sound/messages/warning/warning_fighter_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_land_radi = game::exe::var::text::sound_messages_warning_warning_land_radi;   // "sound/messages/warning/warning_land_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_ship_radi = game::exe::var::text::sound_messages_warning_warning_ship_radi;   // "sound/messages/warning/warning_ship_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_sub_radio = game::exe::var::text::sound_messages_warning_warning_sub_radio;   // "sound/messages/warning/warning_sub_radio.fsb"
constexpr u32 kText_unit_marker_Group = game::exe::var::text::unit_marker_Group;   // "unit_marker_Group"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(game::exe::var::data::soundSamples);
namespace exe {
inline s32 SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A83FD0, game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 function_5B7550() { return callVia<s32>(k3_005B7550, game::exe::fn::other::fn_5B7550, 0); }
inline s32 function_5B7570(Word self) { return callVia<s32>(k3_005B7570, game::exe::fn::other::fn_5B7570, self); }
inline s32 function_5B77F0(Word self) { return callVia<s32>(k3_005B77F0, game::exe::fn::sound::fn_5B77F0, self); }
inline s32 OwnedObjectList_Clear(Word self) { return callVia<s32>(k3_005B7840, game::exe::fn::other::BSP_OwnedObjectList_Clear_005b7840, self); }
inline s32 function_5B8E10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005B8E10, game::exe::fn::menu::fn_5B8E10, self, {a1, a2, a3, a4, a5}); }
inline s32 EffectSoundSamples_Resize(Word self, Word a1) { return callVia<s32>(k3_005B8FA0, game::exe::fn::sound::BSP_EffectSoundSamples_Resize, self, {a1}); }
inline s32 EffectSoundSamples_AppendRetained(Word self, Word a1) { return callVia<s32>(k3_005B9AF0, game::exe::fn::sound::BSP_EffectSoundSamples_AppendRetained, self, {a1}); }
inline s32 function_5BA1F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005BA1F0, game::exe::fn::menu::fn_5BA1F0, self, {a1, a2, a3, a4}); }
inline bool function_5BCC00(Word self, Word a1) { return callVia<bool>(k3_005BCC00, game::exe::fn::other::fn_5BCC00, self, {a1}); }
inline s32 function_5BCF70(Word self) { return callVia<s32>(k3_005BCF70, game::exe::fn::other::fn_5BCF70, self); }
inline s32 function_5BD050(Word self) { return callVia<s32>(k3_005BD050, game::exe::fn::menu::fn_5BD050, self); }
inline Object_30* function_5BFB90(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_30*>(k3_005BFB90, game::exe::fn::other::fn_5BFB90, self, {a1, a2, a3, a4}); }
inline Object_29* function_5BFF00(Word self, Word a1, Word a2) { return callVia<Object_29*>(k3_005BFF00, game::exe::fn::menu::fn_5BFF00, self, {a1, a2}); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, game::exe::fn::voice::stop, self); }
}
}
