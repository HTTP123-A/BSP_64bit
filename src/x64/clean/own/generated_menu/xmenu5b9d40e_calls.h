// xmenu5b9d40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5b9d40e_types.h"

namespace game::xmenu5b9d40e {
constexpr u32 kFunction_Record14_Clear = 0x5B7FA0;
constexpr u32 kFunction_VoiceSlot_Destroy = 0x5B7FC0;
constexpr u32 kTable_HudMinimapIconEntry = 0xCF1158;   // table of functions
constexpr u32 kTable_HudMinimapMarker = 0xCF1154;   // table of functions
constexpr u32 kTable_Unknown = 0xCF0ED8;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_item_building_Icon = 0xCF1220;   // "item_building_Icon"
constexpr u32 kText_item_marker_Icon = 0xCF120C;   // "item_marker_Icon"
constexpr u32 kText_item_plane_Icon = 0xCF1244;   // "item_plane_Icon"
constexpr u32 kText_item_ship_Icon = 0xCF1254;   // "item_ship_Icon"
constexpr u32 kText_item_sub_Icon = 0xCF1234;   // "item_sub_Icon"
constexpr u32 kText_minimap_compass_Icon = 0xCF1280;   // "minimap_compass_Icon"
constexpr u32 kText_minimap_dir_Icon = 0xCF1170;   // "minimap_dir_Icon"
constexpr u32 kText_minimap_units_blue_Group = 0xCF11D8;   // "minimap_units_blue_Group"
constexpr u32 kText_minimap_units_grey_Group = 0xCF11BC;   // "minimap_units_grey_Group"
constexpr u32 kText_minimap_units_red_Group = 0xCF11F4;   // "minimap_units_red_Group"
constexpr u32 kText_minimap_units_silver_Group = 0xCF1184;   // "minimap_units_silver_Group"
constexpr u32 kText_minimap_units_white_Group = 0xCF1264;   // "minimap_units_white_Group"
constexpr u32 kText_minimap_units_yellow_Group = 0xCF11A0;   // "minimap_units_yellow_Group"
constexpr u32 kText_sound_messages_warning_warning_enemy_rad = 0xCF0F00;   // "sound/messages/warning/warning_enemy_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_fighter_r = 0xCF0FC0;   // "sound/messages/warning/warning_fighter_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_land_radi = 0xCF0F60;   // "sound/messages/warning/warning_land_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_ship_radi = 0xCF0F30;   // "sound/messages/warning/warning_ship_radio.fsb"
constexpr u32 kText_sound_messages_warning_warning_sub_radio = 0xCF0F90;   // "sound/messages/warning/warning_sub_radio.fsb"
constexpr u32 kText_unit_marker_Group = 0xCF115C;   // "unit_marker_Group"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<SoundSampleCache>& g_F8BBE8 = global<Ref<SoundSampleCache>>(0xF8BBE8);
namespace exe {
inline s32 SoundSampleCache_AcquireByName(Word self, Word a1, Word a2) { return call<s32>(0xA83FD0, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_5B7550() { return call<s32>(0x5B7550, 0); }
inline s32 function_5B7570(Word self) { return call<s32>(0x5B7570, self); }
inline s32 function_5B77F0(Word self) { return call<s32>(0x5B77F0, self); }
inline s32 OwnedObjectList_Clear(Word self) { return call<s32>(0x5B7840, self); }
inline s32 function_5B8E10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005B8E10, 0x5B8E10, self, {a1, a2, a3, a4, a5}); }
inline s32 EffectSoundSamples_Resize(Word self, Word a1) { return call<s32>(0x5B8FA0, self, {a1}); }
inline s32 EffectSoundSamples_AppendRetained(Word self, Word a1) { return callVia<s32>(k3_005B9AF0, 0x5B9AF0, self, {a1}); }
inline s32 function_5BA1F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_005BA1F0, 0x5BA1F0, self, {a1, a2, a3, a4}); }
inline bool function_5BCC00(Word self, Word a1) { return call<bool>(0x5BCC00, self, {a1}); }
inline s32 function_5BCF70(Word self) { return call<s32>(0x5BCF70, self); }
inline s32 function_5BD050(Word self) { return callVia<s32>(k3_005BD050, 0x5BD050, self); }
inline Object_30* function_5BFB90(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_30*>(0x5BFB90, self, {a1, a2, a3, a4}); }
inline Object_29* function_5BFF00(Word self, Word a1, Word a2) { return callVia<Object_29*>(k3_005BFF00, 0x5BFF00, self, {a1, a2}); }
inline s32 VoiceSlot_Stop(Word self) { return callVia<s32>(k3_007026F0, 0x7026F0, self); }
}
}
